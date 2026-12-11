#include "file_handler.hpp"

#include <algorithm>
#include <cstddef>
#include <fstream>

#include "stb_image.h"
#include "stb_image_write.h"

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

int store_image_png(const std::filesystem::path& filename,
                    const Image<>& image) {
    const auto output_path = std::filesystem::path(filename) += ".png";
    return stbi_write_png(output_path.string().c_str(), image.width,
                          image.height, image.channels, image.data.get(),
                          image.width * image.channels);
}

int store_image_jpg(const std::filesystem::path& filename,
                    const Image<>& image) {
    const auto output_path = std::filesystem::path(filename) += ".jpg";
    return stbi_write_jpg(output_path.string().c_str(), image.width,
                          image.height, image.channels, image.data.get(), 100);
}

int store_image_bmp(const std::filesystem::path& filename,
                    const Image<>& image) {
    const auto output_path = std::filesystem::path(filename) += ".bmp";
    return stbi_write_bmp(output_path.string().c_str(), image.width,
                          image.height, image.channels, image.data.get());
}

int store_image_ppm(const std::filesystem::path& filename,
                    const Image<>& image) {
    if (image.channels != 1 && image.channels != 3) {
        return 0;
    }
    std::ofstream file(std::filesystem::path(filename) += ".ppm");
    if (!file) {
        return 0;
    }

    file << "P3\n" << image.width << " " << image.height << "\n255\n";
    const auto pixel_count =
        static_cast<std::size_t>(image.width) * image.height;

    if (image.channels == 1) {
        for (std::size_t i = 0; i < pixel_count; ++i) {
            const auto value = static_cast<int>(image.data[i]);
            file << value << " " << value << " " << value << "\n";
        }
    } else if (image.channels == 3) {
        for (std::size_t i = 0; i < pixel_count; ++i) {
            const auto pixel_index = i * 3;
            const auto r = static_cast<int>(image.data[pixel_index]);
            const auto g = static_cast<int>(image.data[pixel_index + 1]);
            const auto b = static_cast<int>(image.data[pixel_index + 2]);
            file << r << " " << g << " " << b << "\n";
        }
    }

    file.close();
    return file ? 1 : 0;
}

int store_image_pgm(const std::filesystem::path& filename,
                    const Image<>& image) {
    if (image.channels != 1) {
        return 0;
    }
    std::ofstream file(std::filesystem::path(filename) += ".pgm");
    if (!file) {
        return 0;
    }

    file << "P2\n" << image.width << " " << image.height << "\n255\n";

    for (std::size_t i = 0;
         i < static_cast<std::size_t>(image.width) * image.height; ++i) {
        const auto value = static_cast<int>(image.data[i]);
        file << value << "\n";
    }

    file.close();
    return file ? 1 : 0;
}

int store_image_pbm(const std::filesystem::path& filename,
                    const Image<>& image) {
    if (image.channels != 1) {
        return 0;
    }
    std::ofstream file(std::filesystem::path(filename) += ".pbm");
    if (!file) {
        return 0;
    }

    file << "P1\n" << image.width << " " << image.height << "\n";

    for (std::size_t i = 0;
         i < static_cast<std::size_t>(image.width) * image.height; ++i) {
        const auto value = static_cast<int>(image.data[i] < 128);
        file << value << "\n";
    }

    file.close();
    return file ? 1 : 0;
}

}  // namespace img_enh
