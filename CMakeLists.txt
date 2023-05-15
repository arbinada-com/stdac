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
        src/locale_utils.cpp
        src/provider_info.cpp
        src/string_utils.cpp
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
        tests/connection_string_test.cpp
        tests/locale_utils_test.cpp
        tests/provider_info_test.cpp
        tests/string_utils_test.cpp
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



