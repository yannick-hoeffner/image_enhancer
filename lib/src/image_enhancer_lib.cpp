#include "image_enhancer_lib.hpp"

#include <omp.h>

#include <iostream>

namespace img_enh {

int test_parallel() {
#pragma omp parallel
    {
        int thread_id = omp_get_thread_num();
#pragma omp critical
        std::cout << "Hello from thread " << thread_id << std::endl;
    }
    return 0;
}

int dummy_image_function(img_enh::Image<unsigned char>& image) {
    int x_third = image.width / 3;
// since the image struct only holds pointers to the image data,
// it is safe to declare this variable shared in openmp
#pragma omp parallel for shared(image, x_third)
    for (int y = image.height / 3; y < image.height * 2 / 3; ++y) {
        unsigned char* pixel = image.get_by_coords(x_third, y);
        for (int i = 0; i < image.channels * x_third; ++i) {
            pixel[i] = 0;
        }
#pragma omp critical
        std::cout << "Thread " << omp_get_thread_num() << " processing row "
                  << y << std::endl;
    }
    return 0;
}

}  // namespace img_enh