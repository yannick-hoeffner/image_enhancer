#include <filesystem>
#include <iostream>
#include <string_view>

#include "binarization_bataineh.hpp"
#include "binarization_bradley_roth.hpp"
#include "binarization_niblack.hpp"
#include "binarization_nick.hpp"
#include "binarization_sauvola.hpp"
#include "binarization_su.hpp"
#include "file_handler.hpp"

const char* flag_usage_string =
    "(--bin_bradley_roth \
| --bin_bataineh \
| --bin_niblack \
| --bin_nick \
| --bin_sauvola \
| --store_png \
| --store_jpg \
| --store_bmp \
| --store_ppm \
| --store_pgm \
| --store_pbm)";

enum MethodFlag {
    bradley_roth,
    bataineh,
    niblack,
    nick,
    sauvola,
    su,
    store_png,
    store_jpg,
    store_bmp,
    store_ppm,
    store_pgm,
    store_pbm,
    invalid
};

MethodFlag parse_argument(const std::string_view argument) {
    if (argument == "--bin_bradley_roth") {
        return bradley_roth;
    } else if (argument == "--bin_bataineh") {
        return bataineh;
    } else if (argument == "--bin_niblack") {
        return niblack;
    } else if (argument == "--bin_nick") {
        return nick;
    } else if (argument == "--bin_sauvola") {
        return sauvola;
    } else if (argument == "--bin_su") {
        return su;
    } else if (argument == "--store_png") {
        return store_png;
    } else if (argument == "--store_jpg") {
        return store_jpg;
    } else if (argument == "--store_bmp") {
        return store_bmp;
    } else if (argument == "--store_ppm") {
        return store_ppm;
    } else if (argument == "--store_pgm") {
        return store_pgm;
    } else if (argument == "--store_pbm") {
        return store_pbm;
    } else {
        return invalid;
    }
}

int main(int argc, char* argv[]) {
    const auto usage = [&] {
        std::cerr << "Usage: " << argv[0] << " <image_file> "
                  << flag_usage_string << '\n';
        return 1;
    };

    if (argc < 2) {
        std::cerr << "Error: Missing input image.\n";
        return usage();
    }
    if (argc < 3) {
        std::cerr << "Error: Specify what to do with the image!\n";
        return usage();
    }
    const char* filename = argv[1];
    auto image = img_enh::load_image(filename);
    img_enh::Image output;
    if (!image.data) {
        std::cerr << "Error: Could not load " << filename << '\n';
        return 1;
    }

    const std::filesystem::path file_path(filename);
    const auto output_base =
        file_path.parent_path() / ("output_" + file_path.stem().string());

    int store_count = 0;
    std::filesystem::path output_path =
        output_base.string() + "_" + std::to_string(store_count);

    bool is_store_flag;
    for (int i = 2; i < argc; ++i) {
        is_store_flag = false;
        const std::string_view argument = argv[i];
        switch (parse_argument(argument)) {
            case bradley_roth:
                output = img_enh::binarization_bradley_roth(image);
                break;
            case bataineh:
                output = img_enh::binarization_bataineh(image);
                break;
            case niblack:
                output = img_enh::binarization_niblack(image);
                break;
            case nick:
                output = img_enh::binarization_nick(image);
                break;
            case sauvola:
                output = img_enh::binarization_sauvola(image);
                break;
            case su:
                output = img_enh::binarization_su(image);
                break;
            case store_png:
                is_store_flag = true;
                if (!img_enh::store_image_png(output_path, image)) {
                    std::cerr << "Error: Could not write " << output_path
                              << '\n';
                    return usage();
                }
                break;
            case store_jpg:
                is_store_flag = true;
                if (!img_enh::store_image_jpg(output_path, image)) {
                    std::cerr << "Error: Could not write " << output_path
                              << '\n';
                    return usage();
                }
                break;
            case store_bmp:
                is_store_flag = true;
                if (!img_enh::store_image_bmp(output_path, image)) {
                    std::cerr << "Error: Could not write " << output_path
                              << '\n';
                    return usage();
                }
                break;
            case store_ppm:
                is_store_flag = true;
                if (!img_enh::store_image_ppm(output_path, image)) {
                    std::cerr << "Error: Could not write " << output_path
                              << '\n';
                    return usage();
                }
                break;
            case store_pgm:
                is_store_flag = true;
                if (!img_enh::store_image_pgm(output_path, image)) {
                    std::cerr << "Error: Could not write " << output_path
                              << '\n';
                    return usage();
                }
                break;
            case store_pbm:
                is_store_flag = true;
                if (!img_enh::store_image_pbm(output_path, image)) {
                    std::cerr << "Error: Could not write " << output_path
                              << '\n';
                    return usage();
                }
                break;
            case invalid:
                std::cerr << "Error: Unexpected argument " << argument << '\n';
                return usage();
            default:
                break;
        }
        if (!is_store_flag) {
            // swap data pointer by implicitely defined move assignment operator
            image = std::move(output);
        } else {
            ++store_count;
            output_path =
                output_base.string() + "_" + std::to_string(store_count);
        }
    }

    return 0;
}
