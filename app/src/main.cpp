#include <filesystem>
#include <iostream>
#include <string_view>

#include "binarization_bradley_roth.hpp"
#include "file_handler.hpp"

int main(int argc, char* argv[]) {
    const auto usage = [&] {
        std::cerr << "Usage: " << argv[0]
                  << " <image_file> --binarization_bradley_roth\n";
        return 1;
    };

    if (argc < 2) {
        std::cerr << "Error: Missing input image.\n";
        return usage();
    }
    const char* filename = argv[1];

    bool bradley_roth_selected = false;
    for (int i = 2; i < argc; ++i) {
        const std::string_view argument = argv[i];
        if (argument == "--binarization_bradley_roth") {
            if (bradley_roth_selected) {
                std::cerr << "Error: Specify exactly one method flag.\n";
                return usage();
            }
            bradley_roth_selected = true;
        } else {
            std::cerr << "Error: Unexpected argument " << argument << '\n';
            return usage();
        }
    }
    if (!bradley_roth_selected) {
        std::cerr << "Error: Missing method flag.\n";
        return usage();
    }

    const auto image = img_enh::load_image_u8(filename);
    if (!image.data) {
        std::cerr << "Error: Could not load " << filename << '\n';
        return 1;
    }

    const int window_size = 2 * (image.width / 16) + 1; // Paper suggests 1/8 of the image width, we need an odd number
    const int threshold = 15; // Paper suggests 15% of the local mean
    const auto output =
        img_enh::binarization_bradley_roth(image, window_size, threshold);

    const std::filesystem::path file_path(filename);
    const auto output_path =
        file_path.parent_path() / ("output_" + file_path.filename().string());

    if (!img_enh::store_image(output_path.string().c_str(), output, img_enh::PNG)) {
        std::cerr << "Error: Could not write " << output_path << '\n';
        return 1;
    }

    return 0;
}
