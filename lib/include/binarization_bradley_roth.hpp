#pragma once

#include "image_enhancer_lib.hpp"

namespace img_enh {

/**
 * Binarize a scan using Bradley and Roth's local mean threshold.
 * Paper:
 * https://people.scs.carleton.ca/~roth/iit-publications-iti/docs/gerh-50002.pdf
 * @param image Gray-scale image to binarize.
 * @param window_size Positive odd side length in pixels, or zero to use
 *        roughly one-eighth of the image width (2 * floor(width / 16) + 1).
 * @param percent Pixel intensity must be at least this percentage below
 *        the local mean to become black. Valid range is 0 through 100.
 * @return Single-channel image containing black (0) and white (255).
 * @throws std::invalid_argument For invalid image metadata or parameters.
 */
Image<> binarization_bradley_roth(const Image<>& image, int window_size = 0,
                                  int percent = 15);

}  // namespace img_enh
