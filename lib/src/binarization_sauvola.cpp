#include "binarization_sauvola.hpp"

#include <algorithm>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace img_enh {

Image<unsigned char> binarization_sauvola(const Image<unsigned char>& image) {
    if (!image.data || image.width <= 0 || image.height <= 0 || image.channels != 1) {
        throw std::invalid_argument(
            "Expected a nonempty image");
    }

}

}  // namespace img_enh
