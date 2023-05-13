cmake_minimum_required(VERSION 3.5)

project(stdac-tests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(stdac-tests)

add_subdirectory(
    ${CMAKE_CURRENT_SOURCE_DIR}/../stdac-lib
    ${CMAKE_CURRENT_SOURCE_DIR}/../stdac-lib/bin/${CMAKE_BUILD_TYPE}
)

target_sources(stdac-tests
    PRIVATE
        main.cpp
        connection_string_test.cpp
        locale_utils_test.cpp
        provider_info_test.cpp
        string_utils_test.cpp
)

target_include_directories(stdac-tests
    PRIVATE
        ../stdac-lib/include
        ../stdac-lib/src
)

target_link_directories(stdac-tests
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../stdac-lib/bin/${CMAKE_BUILD_TYPE}
)

target_link_libraries(stdac-tests
    PRIVATE
        stdac
        gtest
        fmt
)

