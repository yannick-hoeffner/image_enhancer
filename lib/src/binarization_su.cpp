#include "binarization_su.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace img_enh {

Image<> binarization_su(const Image<>& image, int window_size,
                        std::size_t minimum_high_contrast_pixels) {
    if (!image.data || image.width <= 0 || image.height <= 0 ||
        image.channels != 1) {
        throw std::invalid_argument("Expected a nonempty grayscale image");
    }
    if (window_size <= 0) {
        throw std::invalid_argument("Window size must be positive");
    }
    if (minimum_high_contrast_pixels == 0) {
        throw std::invalid_argument(
            "Minimum high contrast pixels must be positive");
    }

    const std::size_t width = image.width;
    const std::size_t height = image.height;
    const std::size_t pixel_count = width * height;

    /**
     *
     *  STEP 1: Compute local contrast map using 3x3 windows.
     *  As in section 2.1 of the paper.
     *
     */
    AlignedVector<double> contrast(pixel_count);
    double min_contrast = std::numeric_limits<double>::max();
    double max_contrast = 0.0;
    constexpr double epsilon = 1e-16;

#pragma omp parallel for schedule(static) reduction(min : min_contrast) \
    reduction(max : max_contrast)
    for (std::size_t y = 0; y < height; ++y) {
        const std::size_t y1 = std::max(y - 1, std::size_t(0));
        const std::size_t y2 = std::min(height - 1, y + 1);
        for (std::size_t x = 0; x < width; ++x) {
            unsigned char local_min = std::numeric_limits<unsigned char>::max();
            unsigned char local_max = 0;
            const std::size_t x1 = std::max(x - 1, std::size_t(0));
            const std::size_t x2 = std::min(width - 1, x + 1);

            for (std::size_t j = y1; j <= y2; ++j) {
                for (std::size_t i = x1; i <= x2; ++i) {
                    const unsigned char value = image.data[j * width + i];
                    local_min = std::min(local_min, value);
                    local_max = std::max(local_max, value);
                }
            }

            const double value = static_cast<double>(local_max - local_min) /
                                 (local_max + local_min + epsilon);
            const std::size_t index = y * width + x;
            contrast[index] = value;
            min_contrast = std::min(min_contrast, value);
            max_contrast = std::max(max_contrast, value);
        }
    }

    /**
     *
     *  STEP 2: Apply Otsu's global threshold to detect high contrast pixels.
     *  As in section 2.2 of the paper.
     *
     *  N. Otsu. A threshold selection method from gray level histogram.
     *  IEEE Transactions on System, Man, Cybernetics, 19(1):62–66, January
     *  1978.
     */
    std::vector<bool> high_contrast(
        pixel_count,
        false);  // std::vector<bool> is special, thus no AlignedVector
    const double contrast_range = max_contrast - min_contrast;
    if (contrast_range > 0.0) {
        std::array<std::size_t, 256> histogram{};
        std::uint64_t total_intensity = 0;
#pragma omp parallel for schedule(static) reduction(+ : total_intensity)
        for (std::size_t i = 0; i < contrast.size(); ++i) {
            const double value = contrast[i];
            const auto bin = static_cast<std::size_t>((value - min_contrast) *
                                                      255.0 / contrast_range);
#pragma omp atomic
            ++histogram[bin];
            total_intensity += bin;
        }

        const double total_count = static_cast<double>(pixel_count);
        double background_count = 0.0;
        double background_intensity = 0.0;
        double max_between_class_variance = -1.0;
        std::size_t otsu_threshold = 0;
        // assume that the loop index is the threshold in the histogram (0-255)
        // iterate over all possible thresholds
        // chose that which maximizes the between-class variance
        for (std::size_t bin = 0; bin < histogram.size(); ++bin) {
            background_count += histogram[bin];
            background_intensity += static_cast<double>(bin * histogram[bin]);
            const double foreground_count = total_count - background_count;
            if (background_count == 0.0 || foreground_count == 0.0) {
                continue;
            }

            const double background_mean =
                background_intensity /
                background_count;  // mu_0 / Equation (4) Otsu's paper
            const double foreground_mean =
                (static_cast<double>(total_intensity) - background_intensity) /
                foreground_count;  // mu_1 / Equation (5) Otsu's paper
            const double difference = background_mean - foreground_mean;
            const double between_class_variance =
                background_count * foreground_count * difference *
                difference;  // sigma_b^2 / Equation (14) Otsu's paper
            if (between_class_variance > max_between_class_variance) {
                max_between_class_variance = between_class_variance;
                otsu_threshold = bin;
            }
        }

#pragma omp parallel for schedule(static)
        for (std::size_t index = 0; index < pixel_count; ++index) {
            const auto bin = static_cast<std::size_t>(
                (contrast[index] - min_contrast) * 255.0 / contrast_range);
            high_contrast[index] = bin > otsu_threshold;
        }
    }

    /**
     * Preparation for step 3: estimate stroke width from horizontal contrast
     * peaks.
     */
    AlignedVector<std::size_t> distance_histogram(width + 1, 0);
    for (std::size_t y = 0; y < height; ++y) {
        bool have_previous_peak = false;
        std::size_t previous_peak_x = 0;
        for (std::size_t x = 0; x < width; ++x) {
            const double value = contrast[y * width + x];
            const bool is_peak =
                (x == 0 || value >= contrast[y * width + x - 1]) &&
                (x + 1 == width || value > contrast[y * width + x + 1]);
            if (!is_peak) {
                continue;
            }
            if (have_previous_peak) {
                ++distance_histogram[x - previous_peak_x];
            }
            previous_peak_x = x;
            have_previous_peak = true;
        }
    }

    std::size_t estimated_stroke_width = 0;
    std::size_t most_frequent_distance = 0;
    for (std::size_t distance = 1; distance < distance_histogram.size();
         ++distance) {
        if (distance_histogram[distance] > most_frequent_distance) {
            most_frequent_distance = distance_histogram[distance];
            estimated_stroke_width = distance;
        }
    }
    const std::size_t threshold_window_size =
        estimated_stroke_width > 0 ? estimated_stroke_width
                                   : static_cast<std::size_t>(window_size);

    /**
     *  Precompute integral images to speed up computations in step 2.3
     */
    AlignedVector<std::uint64_t> count_integral(pixel_count, 0);
    AlignedVector<std::uint64_t> intensity_integral(pixel_count, 0);
    AlignedVector<std::uint64_t> squared_intensity_integral(pixel_count, 0);
    for (std::size_t y = 0; y < height; ++y) {
        std::uint64_t row_count = 0;
        std::uint64_t row_intensity = 0;
        std::uint64_t row_squared_intensity = 0;
        for (std::size_t x = 0; x < width; ++x) {
            const std::size_t index = y * width + x;
            if (high_contrast[index]) {
                const std::uint64_t value = image.data[index];
                ++row_count;
                row_intensity += value;
                row_squared_intensity += value * value;
            }
            if (y == 0) {
                count_integral[index] = row_count;
                intensity_integral[index] = row_intensity;
                squared_intensity_integral[index] = row_squared_intensity;
            } else {
                const std::size_t above = (y - 1) * width + x;
                count_integral[index] = row_count + count_integral[above];
                intensity_integral[index] =
                    row_intensity + intensity_integral[above];
                squared_intensity_integral[index] =
                    row_squared_intensity + squared_intensity_integral[above];
            }
        }
    }

    /**
     *  STEP 3: Select foreground pixels that correspond to text and not to
     *  artifacts. As in section 2.3 of the paper.
     */
    const std::size_t top_left_radius = threshold_window_size / 2;
    const std::size_t bottom_right_radius = (threshold_window_size - 1) / 2;
    Image<> output{image.width, image.height, 1,
                   make_aligned_buffer(pixel_count)};
#pragma omp parallel for schedule(static)
    for (std::size_t y = 0; y < height; ++y) {
        const std::size_t y1 = y - std::min(y, top_left_radius);
        const std::size_t y2 = std::min(height - 1, y + bottom_right_radius);
        for (std::size_t x = 0; x < width; ++x) {
            const std::size_t x1 = x - std::min(x, top_left_radius);
            const std::size_t x2 = std::min(width - 1, x + bottom_right_radius);

            const auto rectangle_sum = [&](const auto& integral) {
                const auto bottom_right = integral[y2 * width + x2];
                const auto top_right =
                    y1 > 0 ? integral[(y1 - 1) * width + x2] : 0;
                const auto bottom_left =
                    x1 > 0 ? integral[y2 * width + (x1 - 1)] : 0;
                const auto top_left =
                    x1 > 0 && y1 > 0 ? integral[(y1 - 1) * width + (x1 - 1)]
                                     : 0;
                return (bottom_right - top_right) - (bottom_left - top_left);
            };

            const std::uint64_t count = rectangle_sum(count_integral);
            bool is_text = false;
            if (count > minimum_high_contrast_pixels) {
                const double mean =
                    static_cast<double>(rectangle_sum(intensity_integral)) /
                    count;
                const double squared_mean = static_cast<double>(rectangle_sum(
                                                squared_intensity_integral)) /
                                            count;
                const double deviation =
                    std::sqrt(std::max(0.0, squared_mean - mean * mean));
                is_text = image.data[y * width + x] < mean + deviation / 2.0;
            }
            output.data[y * width + x] = is_text ? 0 : 255;
        }
    }

    return output;
}

}  // namespace img_enh