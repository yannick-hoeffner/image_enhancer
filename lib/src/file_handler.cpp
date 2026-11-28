#include "file_handler.hpp"

#include "stb_image.h"

namespace img_enh {

Image<unsigned char> load_image_u8(const char* filename) {
    int width, height, channels;
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 0);
    return {width, height, channels, std::unique_ptr<unsigned char[]>(data)};
}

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

}  // namespace img_enh