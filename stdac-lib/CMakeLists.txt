cmake_minimum_required(VERSION 3.5)

project(stdac-lib LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

#include_directories(include)

add_library(stdac)

target_sources(stdac
    PRIVATE
        src/connection.cpp
        src/connection_strings.cpp
        src/exceptions.cpp
        src/locale_utils.cpp
        src/provider_info.cpp
        src/string_utils.cpp
)

target_include_directories(stdac
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
