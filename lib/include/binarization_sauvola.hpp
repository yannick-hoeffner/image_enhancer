#pragma once

#include "image_enhancer_lib.hpp"

namespace img_enh {

/**
 * Binarize a scan using Sauvola's method.
 * Paper: https://link.springer.com/content/pdf/10.1007/978-3-642-21587-2_25.pdf
 * @param image Gray-scale image to binarize.
 * @param window_size Positive odd side length in pixels. Windows clip at the
 * image edges.
 * @param k Finite threshold control factor.
 * @param r Positive, finite reference standard deviation in gray levels.
 * @return Single-channel image containing black (0) and white (255).
 * @throws std::invalid_argument For invalid image metadata or parameters.
 */
Image<unsigned char> binarization_sauvola(const Image<unsigned char>& image,
                                          int window_size = 15, double k = 0.2,
                                          double r = 128.0);

}  // namespace img_enh
