#pragma once

#include "image_enhancer_lib.hpp"

namespace img_enh {

/**
 * Binarize a scan using Su's High Contrast Pixel detection.
 * Paper: https://dl.acm.org/doi/pdf/10.1145/1815330.1815351
 *
 * Uses a 3x3 local max/min contrast map with Otsu selection and
 * requires more than `minimum_high_contrast_pixels` selected pixels in the
 * threshold window.
 *
 * @param image Gray-scale image to binarize.
 * @param window_size fallback for the threshold window size if it cannot be
 * estimated from text stroke width.
 * @param minimum_high_contrast_pixels Minimum number of high-contrast pixels
 * required in the local window to count a foreground pixel as text pixel.
 * @return Single-channel image containing black (0) and white (255).
 * @throws std::invalid_argument For invalid image metadata or parameters.
 */
Image<> binarization_su(const Image<>& image, int window_size = 5,
                        std::size_t minimum_high_contrast_pixels = 4);

}  // namespace img_enh