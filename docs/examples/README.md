```sh
cd image_enhancer
mkdir build; cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .

$ ./build/app/ImageEnhancerApp docs/examples/noisy_document_1K.jpg --bin_bradley_roth --store_jpg
$ ./build/app/ImageEnhancerApp docs/examples/color_frech_magazine_2K.jpg --bin_bradley_roth --store_jpg
```