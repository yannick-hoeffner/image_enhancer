#include "binarization_sauvola.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace img_enh {

Image<unsigned char> binarization_sauvola(const Image<unsigned char>& image,
                                          int window_size, double k, double r) {
    if (!image.data || image.width <= 0 || image.height <= 0 ||
        image.channels != 1) {
        throw std::invalid_argument("Expected a nonempty grayscale image");
    }
    if (window_size <= 0 || window_size % 2 == 0) {
        throw std::invalid_argument(
            "Window size must be a positive odd number");
    }
    if (!std::isfinite(k)) {
        throw std::invalid_argument("Threshold control factor must be finite");
    }
    if (!std::isfinite(r) || r <= 0.0) {
        throw std::invalid_argument(
            "Reference standard deviation must be finite and positive");
    }

    const std::size_t width = image.width;
    const std::size_t height = image.height;
    std::vector<std::uint64_t> integral_image(width * height, 0);
    std::vector<std::uint64_t> squared_integral_image(width * height, 0);

    // First pass computes the integral images of intensities and their squares.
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

    const std::size_t radius = window_size / 2;
    Image<unsigned char> output{
        image.width, image.height, 1,
        std::make_unique<unsigned char[]>(width * height)};

#pragma omp parallel for schedule(static)
    for (std::size_t y = 0; y < height; ++y) {
        const std::size_t y1 = y - std::min(y, radius);
        const std::size_t y2 = std::min(height - 1, y + radius);
        for (std::size_t x = 0; x < width; ++x) {
            const std::size_t x1 = x - std::min(x, radius);
            const std::size_t x2 = std::min(width - 1, x + radius);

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

            const double count =
                static_cast<double>((x2 - x1 + 1) * (y2 - y1 + 1));
            const double mean = static_cast<double>(sum) / count;

            const double variance = squared_sum / count - mean * mean;
            const double deviation = std::sqrt(std::max(0.0, variance));
            const double threshold = mean * (1.0 - k * (1.0 - deviation / r));
            const std::size_t index = y * width + x;
            output.data[index] = image.data[index] <= threshold ? 0 : 255;
        }
    }

    return output;
}

}  // namespace img_enh
