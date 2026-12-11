#pragma once

#include <filesystem>

#include "image_enhancer_lib.hpp"

namespace img_enh {

/**
 * Load an image as grayscale with one 8-bit value per pixel.
 * @param filename Path to the image file.
 * @return Loaded grayscale image, or an empty image if decoding fails.
 */
Image<> load_image(const char* filename);

/**
 * Store an image as PNG.
 * @param filename Path to the output file (without extension).
 * @param image Image to store.
 * @return Non-zero on success, zero on failure.
 */
int store_image_png(const std::filesystem::path& filename,
                    const Image<>& image);

/**
 * Store an image as JPEG.
 * @param filename Path to the output file (without extension).
 * @param image Image to store.
 * @return Non-zero on success, zero on failure.
 */
int store_image_jpg(const std::filesystem::path& filename,
                    const Image<>& image);

/**
 * Store an image as BMP.
 * @param filename Path to the output file (without extension).
 * @param image Image to store.
 * @return Non-zero on success, zero on failure.
 */
int store_image_bmp(const std::filesystem::path& filename,
                    const Image<>& image);

/**
 * Store an image as PPM.
 * @param filename Path to the output file (without extension).
 * @param image Image to store.
 * @return Non-zero on success, zero on failure.
 */
int store_image_ppm(const std::filesystem::path& filename,
                    const Image<>& image);

/**
 * Store an image as PGM.
 * @param filename Path to the output file (without extension).
 * @param image Image to store.
 * @return Non-zero on success, zero on failure.
 */
int store_image_pgm(const std::filesystem::path& filename,
                    const Image<>& image);

/**
 * Store an image as PBM.
 * @param filename Path to the output file (without extension).
 * @param image Image to store.
 * @return Non-zero on success, zero on failure.
 */
int store_image_pbm(const std::filesystem::path& filename,
                    const Image<>& image);

}  // namespace img_enh
