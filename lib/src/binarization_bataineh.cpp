#include "binarization_bataineh.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace img_enh {

Image<unsigned char> binarization_bataineh(const Image<unsigned char>& image,
                                           int window_size) {
    if (!image.data || image.width <= 0 || image.height <= 0 ||
        image.channels != 1) {
        throw std::invalid_argument("Expected a nonempty grayscale image");
    }
    if (window_size <= 0) {
        throw std::invalid_argument("Window size must be positive");
    }

    const std::size_t width = image.width;
    const std::size_t height = image.height;
    const std::size_t pixel_count = width * height;
    std::vector<std::uint64_t> integral_image(pixel_count, 0);
    std::vector<std::uint64_t> squared_integral_image(pixel_count, 0);

    // First pass computes the integral images of intensities and their squares
    for (std::size_t y = 0; y < height; ++y) {
        std::uint64_t row_sum = 0;
        std::uint64_t row_squared_sum = 0;
        for (std::size_t x = 0; x < width; ++x) {
            const auto index = y * width + x;
            const std::uint64_t pixel = image.data[index];
            row_sum += pixel;
            row_squared_sum += pixel * pixel;
            if (y == 0) {
                integral_image[index] = row_sum;
                squared_integral_image[index] = row_squared_sum;
            } else {
                const auto above = (y - 1) * width + x;
                integral_image[index] = row_sum + integral_image[above];
                squared_integral_image[index] =
                    row_squared_sum + squared_integral_image[above];
            }
        }
    }

    constexpr double max_intensity = std::numeric_limits<unsigned char>::max();
    const double global_mean = static_cast<double>(integral_image.back()) /
                               pixel_count / max_intensity;

    // Paper suggests a window size of 20 pixels, so if the window size is even,
    // we extend the window one pixel farther up and to the left
    const std::size_t top_left_radius = window_size / 2;
    const std::size_t bottom_right_radius = (window_size - 1) / 2;

    struct WindowStatistics {
        double mean;
        double deviation;
    };

    // Lambda to compute the mean and standard deviation of a window centered at (x, y)
    const auto window_statistics = [&](std::size_t x, std::size_t y) {
        const std::size_t x1 = x - std::min(x, top_left_radius);
        const std::size_t y1 = y - std::min(y, top_left_radius);
        const std::size_t x2 = std::min(width - 1, x + bottom_right_radius);
        const std::size_t y2 = std::min(height - 1, y + bottom_right_radius);

        const auto bottom_right = y2 * width + x2;
        const auto top_right = y1 > 0 ? (y1 - 1) * width + x2 : 0;
        const auto bottom_left = x1 > 0 ? y2 * width + (x1 - 1) : 0;
        const auto top_left =
            x1 > 0 && y1 > 0 ? (y1 - 1) * width + (x1 - 1) : 0;

        const std::uint64_t sum =
            (integral_image[bottom_right] -
             (y1 > 0 ? integral_image[top_right] : 0)) -
            ((x1 > 0 ? integral_image[bottom_left] : 0) -
             (x1 > 0 && y1 > 0 ? integral_image[top_left] : 0));
        const std::uint64_t squared_sum =
            (squared_integral_image[bottom_right] -
             (y1 > 0 ? squared_integral_image[top_right] : 0)) -
            ((x1 > 0 ? squared_integral_image[bottom_left] : 0) -
             (x1 > 0 && y1 > 0 ? squared_integral_image[top_left] : 0));

        const double count = static_cast<double>((x2 - x1 + 1) * (y2 - y1 + 1));
        const double mean = static_cast<double>(sum) / count;
        const double variance = squared_sum / count - mean * mean;

        return WindowStatistics{
            mean / max_intensity, // Window mean normalized to [0, 1]
            std::sqrt(std::max(0.0, variance)) / max_intensity}; // Window standard deviation normalized to [0, 1]
    };

    // Equation (5) normalizes each deviation using the image-wide extrema
    double min_deviation = std::numeric_limits<double>::max();
    double max_deviation = 0.0;
#pragma omp parallel for schedule(static) reduction(min : min_deviation) \
    reduction(max : max_deviation)
    for (std::size_t y = 0; y < height; ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            const double deviation = window_statistics(x, y).deviation;
            min_deviation = std::min(min_deviation, deviation);
            max_deviation = std::max(max_deviation, deviation);
        }
    }

    const double deviation_range = max_deviation - min_deviation;
    Image<unsigned char> output{image.width, image.height, 1,
                                std::make_unique<unsigned char[]>(pixel_count)};

    // Apply equations (4) and (6) on intensities scaled to [0, 1]
#pragma omp parallel for schedule(static)
    for (std::size_t y = 0; y < height; ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            const auto [mean, deviation] = window_statistics(x, y);
            // Equal deviations have no contrast range to normalize
            const double adaptive_deviation =
                deviation_range > 0.0
                    ? (deviation - min_deviation) / deviation_range
                    : 0.0;
            const double denominator =
                (global_mean + deviation) * (adaptive_deviation + deviation);
            // A zero denominator occurs in a flat window. The strict
            // comparison with its mean makes those pixels white
            const double threshold =
                denominator > 0.0
                    ? mean - (mean * mean - deviation) / denominator
                    : mean;
            const std::size_t index = y * width + x;
            output.data[index] =
                image.data[index] / max_intensity < threshold ? 0 : 255;
        }
    }

    return output;
}

}  // namespace img_enh
