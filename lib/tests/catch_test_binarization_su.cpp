#include <stdexcept>

#include "binarization_su.hpp"
#include "binarization_bradley_roth.hpp"
#include "catch.hpp"
#include "test_presets.hpp"

TEST_CASE("Su binarization") {
    auto image = img_enh::tests::generate_uniform_image(100, 100, 128);
    auto result = img_enh::binarization_su(image);
    REQUIRE(result.width == image.width);
    REQUIRE(result.height == image.height);
    for (int i = 0; i < result.width * result.height; ++i) {
        REQUIRE(result.data[i] == 255);
    }

    // test that no runtime errors occur for random image
    image = img_enh::tests::generate_random_image(100, 100);
    result = img_enh::binarization_su(image);
    REQUIRE(result.width == image.width);
    REQUIRE(result.height == image.height);
    

    image = img_enh::tests::generate_rectangle_image(60, 60, 255, 40);
    result = img_enh::binarization_su(image);
    REQUIRE(result.width == image.width);
    REQUIRE(result.height == image.height);
    for (int y = 0; y < result.height; ++y) {
        for (int x = 0; x < result.width; ++x) {
            const int index = y * result.width + x;
            if (y >= 20 && y < 40 && x >= 20 && x < 40) {
                REQUIRE(result.data[index] == 0);
            } else {
                REQUIRE(result.data[index] == 255);
            }
        }
    }
    
    image = img_enh::tests::generate_horizontal_gradient_image(100, 100);
    result = img_enh::binarization_su(image);
    REQUIRE(result.width == image.width);
    REQUIRE(result.height == image.height);
    for (int y = 0; y < result.height; ++y) {
        for (int x = 0; x < result.width; ++x) {
            const int index = y * result.width + x;
            if (x >= 2)
                REQUIRE(result.data[index] == 255 );
            else
                REQUIRE(result.data[index] == 0);
        }
    }


    image = img_enh::tests::generate_horizontal_gradient_image_with_rectangle(100, 100, 128);
    result = img_enh::binarization_su(image);
    REQUIRE(result.width == image.width);
    REQUIRE(result.height == image.height);
    // TODO: add test for horizontal gradient image with rectangle
    // and check whether the implementation is correct
}

TEST_CASE("Su binarization rejects invalid arguments") {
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
