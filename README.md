# Enhancer for scanned images

This repository contains an application/library for enhancing the text quality of scanned images.
This is a university project during the winter term 2026/2027 at FSU Jena for the course "Algorithm Engineering".

# Clone the repository

To clone the repository and initialize its submodules in one step:

```bash
git clone --recurse-submodules git@github.com:yannick-hoeffner/image_enhancer.git
cd image_enhancer
# Or if already cloned without submodules:
git submodule update --init --recursive
```

# Build with CMake

Configure and build the project from the repository root (in Release configuration):
```bash
mkdir build; cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

Run the application:
```bash
./build/app/ImageEnhancerApp
```

Run the tests:
```bash
ctest
```

# Format the code

This software uses [clang-format](https://clang.llvm.org/docs/ClangFormat.html) for automatically formatting the cpp code.
Use the following script from the root directory:

```bash
./format.sh
```
