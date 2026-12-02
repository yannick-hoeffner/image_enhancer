#include "binarization_bradley_roth.hpp"

#include <algorithm>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace img_enh {

Image<unsigned char> binarization_bradley_roth(const Image<unsigned char>& image,
                                        int window_size, int percent) {
    if (!image.data || image.width <= 0 || image.height <= 0 ||
        image.channels < 1 || image.channels > 4) {
        throw std::invalid_argument(
            "Expected a nonempty image with 1 to 4 channels");
    }
    if (window_size <= 0 || (window_size > 0 && window_size % 2 == 0)) {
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
                integral_image[index] =
                    row_sum + integral_image[(y - 1) * width + x];
            }
        }
    }

    // 2. Second pass applies the Roth and Bradley thresholding algorithm
    const std::size_t s = window_size / 2;
    Image<unsigned char> output{
        static_cast<int>(width), static_cast<int>(height), 1,
        std::make_unique<unsigned char[]>(width * height)};

#pragma omp parallel for schedule(static)
    for (std::size_t y = 0; y < height; ++y) {
        for (std::size_t x = 0; x < width; ++x) {
            const std::size_t x1 =
                std::max<int64_t>(0, static_cast<int64_t>(x) - s);
            const std::size_t y1 =
                std::max<int64_t>(0, static_cast<int64_t>(y) - s);
            const std::size_t x2 = std::min(width - 1, x + s);
            const std::size_t y2 = std::min(height - 1, y + s);

            const std::size_t count = (x2 - x1 + 1) * (y2 - y1 + 1);
            const std::uint64_t sum =
                integral_image[y2 * width + x2] -
                (y1 > 0 ? integral_image[(y1 - 1) * width + x2]
                        : 0) -  // Area above
                (x1 > 0 ? integral_image[y2 * width + (x1 - 1)]
                        : 0) +  // Area to the left
                (x1 > 0 && y1 > 0 ? integral_image[(y1 - 1) * width + (x1 - 1)]
                                  : 0);  // Area above and to the left

            const double local_mean = static_cast<double>(sum) / count;
            const double pixel =
                static_cast<double>(image.data.get()[y * width + x]);

            const auto threshold =
                static_cast<std::uint64_t>(sum * (100 - percent) / 100);
            output.data.get()[y * width + x] =
                (pixel * count <= threshold) ? 0 : 255;
        }
    }

    return output;
}

}  // namespace img_enh
