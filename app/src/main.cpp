#include <filesystem>
#include <iostream>

#include "file_handler.hpp"
#include "image_enhancer_lib.hpp"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <image_file>" << std::endl;
        return 1;
    }
    const char* filename = argv[1];

    std::filesystem::path file_path(filename);
    if (!std::filesystem::exists(file_path)) {
        std::cerr << "Error: File " << filename << " does not exist."
                  << std::endl;
        return 1;
    }

    img_enh::Image<unsigned char> image = img_enh::load_image_u8(filename);

    img_enh::dummy_image_function(image);

    std::filesystem::path output_path =
        file_path.parent_path() / ("output_" + file_path.filename().string());

    img_enh::store_image(output_path.c_str(), image, img_enh::PNG);

    return 0;
}