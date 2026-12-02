#include "file_handler.hpp"

#include <algorithm>
#include <cstddef>

#include "stb_image.h"

namespace img_enh {

Image<unsigned char> load_image_u8(const char* filename) {
    int width, height;
    std::unique_ptr<unsigned char, decltype(&stbi_image_free)> decoded(
        stbi_load(filename, &width, &height, nullptr, STBI_grey),
        stbi_image_free);
    if (!decoded) {
        return {0, 0, STBI_grey, nullptr};
    }

    const auto pixel_count = static_cast<std::size_t>(width) * height;
    auto data = std::make_unique_for_overwrite<unsigned char[]>(pixel_count);
    std::copy_n(decoded.get(), pixel_count, data.get());
    return {width, height, STBI_grey, std::move(data)};
}

/*
Image<unsigned short> load_image_u16(const char* filename) {
    int width, height, channels;
    unsigned short* data =
        stbi_load_16(filename, &width, &height, &channels, 0);
    return {width, height, channels, std::unique_ptr<unsigned short[]>(data)};
}

Image<float> load_image_f(const char* filename) {
    int width, height, channels;
    float* data = stbi_loadf(filename, &width, &height, &channels, 0);
    return {width, height, channels, std::unique_ptr<float[]>(data)};
}
*/

}  // namespace img_enh
