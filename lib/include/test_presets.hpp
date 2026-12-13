#pragma once

#include "image_enhancer_lib.hpp"

// WARNING: THE SYMBOLS OF THIS NAMESPACE ONLY COMPILE IN THE TEST-BUILD!
namespace img_enh::tests {

/**
 * Generates a uniform image filled with the specified value.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param fill_value The value to fill the image with.
 * @return The generated uniform image.
 */
Image<> generate_uniform_image(int width, int height, unsigned char fill_value);

/**
 * Generates an image with a rectangle in the center.
 * The rectangle occupies exactly the central third of the image in both
 * dimensions.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param bg_value The background value.
 * @param fg_value The foreground (rectangle) value.
 * @return The generated rectangle image.
 */
Image<> generate_rectangle_image(int width, int height, unsigned char bg_value,
                                 unsigned char fg_value);

/**
 * Generates an image with random pixel values.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param seed The seed for the random number generator.
 * @return The generated random image.
 */
Image<> generate_random_image(int width, int height, int seed = 42);

/**
 * Generates an image with a horizontal gradient.
 * @param width The width of the image.
 * @param height The height of the image.
 * @param start_value The starting value of the gradient.
 * @param end_value The ending value of the gradient.
 * @return The generated horizontal gradient image.
 */
Image<> generate_horizontal_gradient_image(int width, int height,
                                           unsigned char start_value = 0,
                                           unsigned char end_value = 255);

Image<> generate_horizontal_gradient_image_with_rectangle(
    int width, int height, unsigned char rect_value,
    unsigned char start_value = 0, unsigned char end_value = 255);

}  // namespace img_enh::tests
