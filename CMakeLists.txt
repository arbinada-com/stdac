cmake_minimum_required(VERSION 3.5)

project(stdac LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

function(compile_features target)
    target_compile_features(${target} PUBLIC cxx_std_20)
    if (CMAKE_COMPILER_IS_GNUCXX)
       target_compile_options(${target} PUBLIC -fmodules-ts)
    endif ()
endfunction()

if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(STDAC_DEBUG_POSTFIX d CACHE STRING "Debug library postfix")
set(STDAC_LIB_TARGET_NAME stdac)
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
  set(STDAC_LIB_TARGET_NAME ${STDAC_LIB_TARGET_NAME}${STDAC_DEBUG_POSTFIX})
endif ()

add_library(${STDAC_LIB_TARGET_NAME})

target_sources(${STDAC_LIB_TARGET_NAME}
    PRIVATE
        src/connection.cpp
        src/connection_strings.cpp
        src/data_providers.cpp
        src/exceptions.cpp
        src/provider_info.cpp
        src/utils/config_utils.hpp
        src/utils/config_utils.cpp
        src/utils/locale_utils.hpp
        src/utils/locale_utils.cpp
        src/utils/numeric_parser.hpp
        src/utils/numeric_parser.cpp
        src/utils/string_utils.hpp
        src/utils/string_utils.cpp
        src/utils/test_utils.hpp
        src/utils/test_utils.cpp
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac/connection.hpp
)

target_include_directories(${STDAC_LIB_TARGET_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

compile_features(${STDAC_LIB_TARGET_NAME})

#
# Tests
#
set(STDAC_TEST_TARGET_NAME stdac-tests)

add_executable(${STDAC_TEST_TARGET_NAME})

target_sources(${STDAC_TEST_TARGET_NAME}
    PRIVATE
        tests/main.cpp
        tests/dac_fixture.hpp
        tests/dac_fixture.cpp
        tests/connection_string_test.cpp
        tests/connection_test.cpp
        tests/provider_info_test.cpp
        tests/utils/config_utils_test.cpp
        tests/utils/locale_utils_test.hpp
        tests/utils/locale_utils_test.cpp
        tests/utils/numeric_parser_test.cpp
        tests/utils/string_utils_test.cpp
)

target_include_directories(${STDAC_TEST_TARGET_NAME}
    PRIVATE
        ./include
        ./src
)

target_link_directories(${STDAC_TEST_TARGET_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/bin/${CMAKE_BUILD_TYPE}
)

target_link_libraries(${STDAC_TEST_TARGET_NAME}
    PRIVATE
        ${STDAC_LIB_TARGET_NAME}
        gtest
        fmt
)

compile_features(${STDAC_TEST_TARGET_NAME})



