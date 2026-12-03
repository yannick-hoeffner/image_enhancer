#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

#include "binarization_niblack.hpp"
#include "binarization_nick.hpp"
#include "binarization_sauvola.hpp"
#include "catch.hpp"

TEST_CASE("Local thresholds match direct calculations on clipped windows") {
    constexpr int width = 29;
    constexpr int height = 27;
    img_enh::Image<unsigned char> image{
        width, height, 1, std::make_unique<unsigned char[]>(width * height)};
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            image.data[y * width + x] = (17 * x + 41 * y) % 256;
        }
    }

    const auto check = [&](const auto& result, int window_size,
                           auto threshold) {
        REQUIRE(result.width == width);
        REQUIRE(result.height == height);
        REQUIRE(result.channels == 1);
        const int radius = window_size / 2;
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                int sum = 0;
                int squared_sum = 0;
                int count = 0;
                for (int j = std::max(0, y - radius);
                     j <= std::min(height - 1, y + radius); ++j) {
                    for (int i = std::max(0, x - radius);
                         i <= std::min(width - 1, x + radius); ++i) {
                        const int pixel = image.data[j * width + i];
                        sum += pixel;
                        squared_sum += pixel * pixel;
                        ++count;
                    }
                }
                const double mean = static_cast<double>(sum) / count;
                const double variance =
                    static_cast<double>(squared_sum) / count - mean * mean;
                const auto index = y * width + x;
                REQUIRE(result.data[index] ==
                        (image.data[index] <=
                                 threshold(mean, variance, squared_sum, count)
                             ? 0
                             : 255));
            }
        }
    };

    check(img_enh::binarization_niblack(image), 25,
          [](double mean, double variance, int, int) {
              return mean - 0.2 * std::sqrt(variance);
          });
    check(img_enh::binarization_sauvola(image), 15,
          [](double mean, double variance, int, int) {
              return mean * (0.8 + 0.2 * std::sqrt(variance) / 128.0);
          });
    check(img_enh::binarization_nick(image), 19,
          [](double mean, double, int squared_sum, int count) {
              return mean -
                     0.2 * std::sqrt((squared_sum - mean * mean) / count);
          });
}

TEST_CASE("Local thresholds accept custom parameters and one-pixel windows") {
    img_enh::Image<unsigned char> image{3, 1, 1,
                                        std::make_unique<unsigned char[]>(3)};
    image.data[0] = 100;
    image.data[1] = 76;
    image.data[2] = 100;

    REQUIRE(img_enh::binarization_niblack(image, 1).data[1] == 0);
    REQUIRE(img_enh::binarization_sauvola(image, 1).data[1] == 255);
    REQUIRE(img_enh::binarization_nick(image, 1).data[1] == 0);
    REQUIRE(img_enh::binarization_niblack(image, 3, -2.0).data[1] == 255);
    REQUIRE(img_enh::binarization_sauvola(image, 3, 0.5, 16.0).data[1] == 0);
    REQUIRE(img_enh::binarization_nick(image, 3, -0.2).data[1] == 0);
    REQUIRE(img_enh::binarization_nick(image, 3, -0.25).data[1] == 255);
}

TEST_CASE("Local thresholds reject invalid image metadata and parameters") {
    img_enh::Image<unsigned char> image{1, 1, 1, nullptr};
    REQUIRE_THROWS_AS(img_enh::binarization_niblack(image),
                      std::invalid_argument);
    REQUIRE_THROWS_AS(img_enh::binarization_nick(image), std::invalid_argument);
    REQUIRE_THROWS_AS(img_enh::binarization_sauvola(image),
                      std::invalid_argument);

    image.data = std::make_unique<unsigned char[]>(1);
    REQUIRE_THROWS_AS(img_enh::binarization_niblack(image, 0),
                      std::invalid_argument);
    REQUIRE_THROWS_AS(img_enh::binarization_nick(image, 2),
                      std::invalid_argument);
    REQUIRE_THROWS_AS(img_enh::binarization_sauvola(image, -1),
                      std::invalid_argument);
    REQUIRE_THROWS_AS(img_enh::binarization_sauvola(image, 1, 0.2, 0.0),
                      std::invalid_argument);
    REQUIRE_THROWS_AS(img_enh::binarization_nick(
                          image, 1, std::numeric_limits<double>::quiet_NaN()),
                      std::invalid_argument);
}
