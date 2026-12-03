#include "binarization_bradley_roth.hpp"

#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace img_enh {

Image<unsigned char> binarization_bradley_roth(
    const Image<unsigned char>& image, int window_size, int percent) {
    if (!image.data || image.width <= 0 || image.height <= 0 ||
        image.channels != 1) {
        throw std::invalid_argument("Expected a nonempty image");
    }
    if (window_size < 0 || (window_size > 0 && window_size % 2 == 0)) {
        throw std::invalid_argument(
            "Window size must be zero or a positive odd number");
    }
    if (percent < 0 || percent > 100) {
        throw std::invalid_argument(
            "Threshold percentage must be between 0 and 100");
    }

    const std::size_t width = image.width;
    const std::size_t height = image.height;
    std::vector<std::uint64_t> integral_image(width * height, 0);

    // 1. First pass computes the integral image
    for (std::size_t y = 0; y < height; ++y) {
        std::uint64_t row_sum = 0;
        for (std::size_t x = 0; x < width; ++x) {
            const auto index = y * width + x;
            const auto* pixel = image.data.get() + index;
            row_sum += *pixel;
            if (y == 0) {
                integral_image[index] = row_sum;
            } else {
                const auto above = (y - 1) * width + x;
                integral_image[index] = row_sum + integral_image[above];
            }
        }
    }

    // Default window size of 1/8th of the image width if not specified
    const std::size_t radius =
        window_size == 0 ? image.width / 16 : window_size / 2;
    Image<unsigned char> output{
        static_cast<int>(width), static_cast<int>(height), 1,
        std::make_unique<unsigned char[]>(width * height)};

    // 2. Second pass applies the Roth and Bradley thresholding algorithm
#pragma omp parallel for schedule(static)
    for (std::size_t y = 0; y < height; ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            const std::size_t x1 = x - std::min(x, radius);
            const std::size_t y1 = y - std::min(y, radius);
            const std::size_t x2 = std::min(width - 1, x + radius);
            const std::size_t y2 = std::min(height - 1, y + radius);

            const std::size_t count = (x2 - x1 + 1) * (y2 - y1 + 1);
            const std::uint64_t sum =
                integral_image[y2 * width + x2] -
                (y1 > 0 ? integral_image[(y1 - 1) * width + x2]
                        : 0) -  // Area above
                (x1 > 0 ? integral_image[y2 * width + (x1 - 1)]
                        : 0) +  // Area to the left
                (x1 > 0 && y1 > 0 ? integral_image[(y1 - 1) * width + (x1 - 1)]
                                  : 0);  // Area above and to the left

            const std::uint64_t pixel = image.data[y * width + x];

            // Multiply both sides by count to compare against the local mean.
            const auto threshold = sum * (100 - percent) / 100;
            output.data.get()[y * width + x] =
                (pixel * count <= threshold) ? 0 : 255;
        }
    }

    return output;
}

}  // namespace img_enh
