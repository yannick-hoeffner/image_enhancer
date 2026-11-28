#pragma once

#include <memory>

namespace img_enh {

/**
 * Structure to hold image data.
 * Data is stored consecutively row-wise in memory, starting from top-left pixel
 * and each pixel consists of `channels` consecutive values.
 *
 * @tparam T Data type of the image buffer.
 */
template <typename T>
struct Image {
    /**
     * Width of the image.
     */
    int width;
    /**
     * Height of the image.
     */
    int height;
    /**
     * Number of channels in the image.
     * 1=Y, 2=YA, 3=RGB, 4=RGBA
     */
    int channels;
    /**
     * Smart pointer to the image buffer which automatically manages memory.
     */
    std::unique_ptr<T[]> data;

    /**
     * Get a pointer to the pixel at the specified coordinates.
     *
     * DO NOT USE THE RETRIEVED POINTER AFTER THE IMAGE OBJECT IS DESTROYED,
     * THIS WILL RESULT IN A USE AFTER FREE ERROR!
     *
     * @param x x coordinate
     * @param y y coordinate
     * @return T* pointer to the pixel
     */
    inline T* get_by_coords(int x, int y) {
        return data.get() + (y * width + x) * channels;
    }
};

int test_parallel();

int dummy_image_function(Image<unsigned char>& image);

}  // namespace img_enh