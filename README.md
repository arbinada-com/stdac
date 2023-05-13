# ST DAC

Data access components for C++ applications

# How to build

## Dependencies

### FMT library

As GCC and stdlib++ does not support `std::format` yet, you have to install FMT

* Insatallation guide: https://fmt.dev/latest/usage.html
* GitHub repository: https://github.com/fmtlib/fmt

### Googletest

Required only if you want to build also the tests

Install googletest framework (version 12.x or later). Example:

    cd ~/
    wget https://github.com/google/googletest/archive/refs/tags/release-1.12.1.tar.gz
    tar xf release-1.12.1.tar.gz
    cd googletest-release-1.12.1
    cmake CMakeLists.txt
    sudo make install

## Build library only

Build configuration is "Release" by default. Go to `stdac-lib` directory.

    mkdir build
    cd build
    cmake ..
    make

## Build with tests

Same as for library but use the `stdac-test` directory

