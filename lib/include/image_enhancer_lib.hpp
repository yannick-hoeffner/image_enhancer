#pragma once

#include <cstddef>
#include <memory>
#include <new>
#include <vector>

#include "aligned_allocator.hpp"

namespace img_enh {

// 64 bytes on x86-64
constexpr std::size_t CACHE_SIZE = 64;

/**
 * Custom deleter for aligned memory allocation.
 *
 * @tparam T Data type of the allocated array.
 * @tparam Align Memory alignment in bytes.
 */
template <typename T = unsigned char, std::size_t Align = CACHE_SIZE>
struct AlignedDeleter {
    void operator()(T* data) const noexcept {
        ::operator delete[](data, std::align_val_t{Align});
    }
};

/**
 * Custom typedef alternative to std::unique_ptr for aligned memory allocation.
 *
 * @tparam T Data type of the allocated array.
 * @tparam Align Memory alignment in bytes.
 */
template <typename T = unsigned char, std::size_t Align = CACHE_SIZE>
using AlignedUniquePtr = std::unique_ptr<T[], AlignedDeleter<T, Align>>;

/**
 * Custom alternative to std::make_unique<T[]> for aligned memory allocation.
 *
 * @tparam T Data type of the allocated array.
 * @tparam Align Memory alignment in bytes.
 * @param n Number of elements to allocate.
 * @return AlignedUniquePtr<T, Align> Smart pointer managing the aligned memory.
 */
template <typename T = unsigned char, std::size_t Align = CACHE_SIZE>
inline AlignedUniquePtr<T, Align> make_aligned_buffer(std::size_t n) {
    return AlignedUniquePtr<T, Align>(new (std::align_val_t{Align}) T[n]());
}

/**
 * Structure to hold image data.
 * Data is stored cache-aligned, consecutive, row-wise in memory, starting
 * from top-left pixel and each pixel consists of `channels` consecutive values.
 *
 * @tparam T Data type of the image buffer.
 * @tparam Align Memory alignment in bytes.
 */
template <typename T = unsigned char, std::size_t Align = CACHE_SIZE>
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
    AlignedUniquePtr<T, Align> data;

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

/**
 * Custom aligned vector using AlignedAllocator.
 * @tparam T Data type of the vector elements.
 * @tparam Align Memory alignment in bytes.
 */
template <class T, std::size_t Align = CACHE_SIZE>
using AlignedVector = std::vector<T, AlignedAllocator<T, Align>>;

int test_parallel();

int dummy_image_function(Image<>& image);

}  // namespace img_enh