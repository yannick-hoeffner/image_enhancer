#include <cstdlib>

#include "binarization_bradley_roth.hpp"
#include "catch.hpp"

TEST_CASE("Bradley threshold matches direct clipped window sums") {
    constexpr int width = 17;
    constexpr int height = 7;
    img_enh::Image<unsigned char> image{
        width, height, 1, std::make_unique<unsigned char[]>(width * height)};
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            *image.get_by_coords(x, y) = (17 * x + 41 * y) % 256;
        }
    }

    for (int window : {1, 3, 5, 41}) {
        const auto result = img_enh::binarization_bradley_roth(image, window);
        REQUIRE(result.channels == 1);
        REQUIRE(result.width == width);
        REQUIRE(result.height == height);
        const int radius = window / 2;
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                int sum = 0, count = 0;
                for (int j = 0; j < height; ++j) {
                    for (int i = 0; i < width; ++i) {
                        if (std::abs(i - x) <= radius &&
                            std::abs(j - y) <= radius) {
                            sum += *image.get_by_coords(i, j);
                            ++count;
                        }
                    }
                }
                const int pixel = *image.get_by_coords(x, y);
                const int threshold = 85 * sum / 100;
                REQUIRE(result.data[y * width + x] ==
                        (pixel * count <= threshold ? 0 : 255));
            }
        }
    }
}
