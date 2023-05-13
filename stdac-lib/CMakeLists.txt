cmake_minimum_required(VERSION 3.5)

project(stdac-lib LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
#set(CMAKE_CXX_COMPILER clang++)

if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

#set(STDAC_DEBUG_POSTFIX d CACHE STRING "Debug library postfix")
set(STDAC_LIB_NAME stdac)
#if (CMAKE_BUILD_TYPE STREQUAL "Debug")
#  set(STDAC_LIB_NAME ${STDAC_LIB_NAME}${STDAC_DEBUG_POSTFIX})
#endif ()

add_library(${STDAC_LIB_NAME})

target_sources(${STDAC_LIB_NAME}
    PRIVATE
        src/connection.cpp
        src/connection_strings.cpp
        src/data_providers.cpp
        src/exceptions.cpp
        src/locale_utils.cpp
        src/provider_info.cpp
        src/string_utils.cpp
)

target_include_directories(${STDAC_LIB_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(${STDAC_LIB_NAME} PUBLIC cxx_std_20)
 if (CMAKE_COMPILER_IS_GNUCXX)
   target_compile_options(${STDAC_LIB_NAME} PUBLIC -fmodules-ts)
 endif ()

