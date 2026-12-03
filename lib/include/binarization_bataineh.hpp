#pragma once

#include "image_enhancer_lib.hpp"

namespace img_enh {

/**
 * Binarize a scan using Bataineh's local mean threshold.
 * Paper: https://link.springer.com/content/pdf/10.1007/978-3-642-21587-2_25.pdf
 * @param image Gray-scale image to binarize.
 * @return Single-channel image containing black (0) and white (255).
 * @throws std::invalid_argument For invalid image metadata or parameters.
 */
Image<unsigned char> binarization_bataineh(const Image<unsigned char>& image);

}  // namespace img_enh
