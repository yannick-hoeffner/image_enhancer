#include <stdexcept>

#include "binarization_su.hpp"
#include "catch.hpp"

TEST_CASE("Su binarization detects text from local high-contrast pixels") {
    constexpr int width = 9;
    constexpr int height = 9;
    img_enh::Image<> image{width, height, 1,
                           img_enh::make_aligned_buffer(width * height)};
    for (int i = 0; i < width * height; ++i) {
        image.data[i] = 220;
    }
    for (int y = 3; y < 6; ++y) {
        for (int x = 3; x < 6; ++x) {
            image.data[y * width + x] = 40;
        }
    }

    const auto result = img_enh::binarization_su(image, 5);
    REQUIRE(result.width == width);
    REQUIRE(result.height == height);
    REQUIRE(result.channels == 1);
    REQUIRE(result.data[4 * width + 4] == 0);
    REQUIRE(result.data[4 * width + 2] == 255);
    REQUIRE(result.data[0] == 255);

    const auto one_pixel_window = img_enh::binarization_su(image, 1);
    for (int i = 0; i < width * height; ++i) {
        REQUIRE(one_pixel_window.data[i] == 255);
    }
}

TEST_CASE("Su binarization rejects invalid images and windows") {
    img_enh::Image<> image{1, 1, 1, nullptr};
    REQUIRE_THROWS_AS(img_enh::binarization_su(image), std::invalid_argument);

    image.data = img_enh::make_aligned_buffer(1);
    REQUIRE_THROWS_AS(img_enh::binarization_su(image, 0),
                      std::invalid_argument);
    image.channels = 3;
    REQUIRE_THROWS_AS(img_enh::binarization_su(image), std::invalid_argument);

    image.channels = 1;
    const auto flat_result = img_enh::binarization_su(image);
    REQUIRE(flat_result.data[0] == 255);
}
