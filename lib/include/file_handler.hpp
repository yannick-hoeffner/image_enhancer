#pragma once

#include "image_enhancer_lib.hpp"
#include "stb_image_write.h"

namespace img_enh {

/**
 * Load an image as grayscale with one 8-bit value per pixel.
 * @param filename Path to the image file.
 * @return Loaded grayscale image, or an empty image if decoding fails.
 */
Image<> load_image(const char* filename);

/**
 * Enum for selecting the image format when storing an image.
 */
enum image_format { PNG, JPEG, BMP };

/**
 * Store an image to a file in the specified format.
 * @tparam T Data type of the image buffer.
 * @param filename Path to the output image file.
 * @param image Image object containing the image data.
 * @param format Format to store the image in (PNG, JPEG, BMP).
 * @return int Status code (0 for failure, non-zero for success).
 */
template <typename T = unsigned char, std::size_t Align = CACHE_SIZE>
int store_image(const char* filename, const Image<T, Align>& image,
                image_format format) {
    switch (format) {
        case PNG:
            return stbi_write_png(filename, image.width, image.height,
                                  image.channels, image.data.get(),
                                  image.width * image.channels);
        case JPEG:
            return stbi_write_jpg(filename, image.width, image.height,
                                  image.channels, image.data.get(), 100);
        case BMP:
            return stbi_write_bmp(filename, image.width, image.height,
                                  image.channels, image.data.get());
        default:
            return 0;  // Unsupported format
    }
}

}  // namespace img_enh
