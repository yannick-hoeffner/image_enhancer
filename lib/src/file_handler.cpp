#include "file_handler.hpp"

#include <algorithm>
#include <cstddef>

#include "stb_image.h"

namespace img_enh {

Image<> load_image(const char* filename) {
    int width, height;
    std::unique_ptr<unsigned char, decltype(&stbi_image_free)> decoded(
        stbi_load(filename, &width, &height, nullptr, STBI_grey),
        stbi_image_free);
    if (!decoded) {
        return {0, 0, STBI_grey, nullptr};
    }

    // stb does not guarantee cache-aligned memory, so we move the data
    // This introduces an expensive memory copy, but we hope, that this
    // pays out as performance gains inside the parallel kernels.
    const auto pixel_count = static_cast<std::size_t>(width) * height;
    auto data = make_aligned_buffer(pixel_count);
    std::copy_n(decoded.get(), pixel_count, data.get());

    return {width, height, STBI_grey, std::move(data)};
}

}  // namespace img_enh
