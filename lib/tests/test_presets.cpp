#include "test_presets.hpp"

#include "catch.hpp"

namespace img_enh::tests {

Image<> generate_uniform_image(int width, int height,
                               unsigned char fill_value) {
    img_enh::Image<> image{width, height, 1,
                           img_enh::make_aligned_buffer(width * height)};
    for (int i = 0; i < width * height; ++i) {
        image.data[i] = fill_value;
    }
    return image;
}

Image<> generate_rectangle_image(int width, int height, unsigned char bg_value,
                                 unsigned char fg_value) {
    img_enh::Image<> image{width, height, 1,
                           img_enh::make_aligned_buffer(width * height)};
    for (int i = 0; i < width * height; ++i) {
        image.data[i] = bg_value;
    }
    for (int y = height / 3; y < 2 * height / 3; ++y) {
        for (int x = width / 3; x < 2 * width / 3; ++x) {
            image.data[y * width + x] = fg_value;
        }
    }
    return image;
}

Image<> generate_random_image(int width, int height, int seed) {
    srand(seed);
    img_enh::Image<> image{width, height, 1,
                           img_enh::make_aligned_buffer(width * height)};
    for (int i = 0; i < width * height; ++i) {
        image.data[i] = static_cast<unsigned char>(rand() % 256);
    }
    return image;
}

Image<> generate_horizontal_gradient_image(int width, int height,
                                           unsigned char start_value,
                                           unsigned char end_value) {
    img_enh::Image<> image{width, height, 1,
                           img_enh::make_aligned_buffer(width * height)};
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            image.data[y * width + x] = static_cast<unsigned char>(
                start_value + (end_value - start_value) * x / (width - 1));
        }
    }
    return image;
}

Image<> generate_horizontal_gradient_image_with_rectangle(
    int width, int height, unsigned char rect_value, unsigned char start_value,
    unsigned char end_value) {
    auto image = generate_horizontal_gradient_image(width, height, start_value,
                                                    end_value);
    for (int y = height / 3; y < 2 * height / 3; ++y) {
        for (int x = width / 3; x < 2 * width / 3; ++x) {
            image.data[y * width + x] = rect_value;
        }
    }
    return image;
}

}  // namespace img_enh::tests