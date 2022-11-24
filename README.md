# ST DAC
Data access components for C++ applications

## How to build

Common syntax:

    make [config=(release | debug)] <target>

Build configuration is "release" by default.

### Build library only

    make libstdac

### Build with tests

Install googletest framework (version 12.x or later). Example:

    cd ~/
    wget https://github.com/google/googletest/archive/refs/tags/release-1.12.1.tar.gz
    tar xf release-1.12.1.tar.gz
    cd googletest-release-1.12.1
    cmake CMakeLists.txt
    make
    sudo make install

Build all

    make all

