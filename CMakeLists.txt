cmake_minimum_required(VERSION 3.5)

project(stdac LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread -fpermissive")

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
        src/command.cpp
        src/connection.cpp
        src/connection_pool.hpp
        src/connection_pool.cpp
        src/connection_state.cpp
        src/dataset.cpp
        src/exceptions.cpp
        src/variants.cpp
        src/common/common.hpp
        src/common/connection_strings.hpp
        src/common/connection_strings.cpp
        src/common/metadata.cpp
        src/parsers/connection_string_parser.hpp
        src/parsers/connection_string_parser.cpp
        src/parsers/numeric_parser.hpp
        src/parsers/numeric_parser.cpp
        src/parsers/provider_type_parser.hpp
        src/parsers/provider_type_parser.cpp
        src/parsers/sql_param_parser.hpp
        src/parsers/sql_param_parser.cpp
        src/providers/data_provider_factory.hpp
        src/providers/data_provider_factory.cpp
        src/providers/data_provider_intf.hpp
        src/providers/data_provider_intf.cpp
        src/providers/postgres_data_provider.hpp
        src/providers/postgres_data_provider.cpp
        src/providers/mssql_data_provider.hpp
        src/providers/mssql_data_provider.cpp
        src/utils/config_utils.hpp
        src/utils/config_utils.cpp
        src/utils/locale_utils.hpp
        src/utils/locale_utils.cpp
        src/utils/string_utils.hpp
        src/utils/string_utils.cpp
        src/utils/test_utils.hpp
        src/utils/test_utils.cpp
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac/command.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac/connection.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac/connection_state.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac/containers.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac/dataset.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac/dbtypes.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac/exceptions.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac/metadata.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/include/stdac/variants.hpp
)

target_include_directories(${STDAC_LIB_TARGET_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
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
        tests/command_test.cpp
        tests/connection_test.cpp
        tests/dac_fixture.hpp
        tests/dac_fixture.cpp
        tests/dataset_test.cpp
        tests/variants_test.cpp
        tests/common/containers_test.cpp
        tests/common/metadata_test.cpp
        tests/parsers/connection_string_parser_test.cpp
        tests/parsers/numeric_parser_test.cpp
        tests/parsers/provider_type_parser_test.cpp
        tests/parsers/sql_param_parser_test.cpp
        tests/utils/config_utils_test.cpp
        tests/utils/locale_utils_test.hpp
        tests/utils/locale_utils_test.cpp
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
        pq
        sybdb
        fmt
        pthread
)

compile_features(${STDAC_TEST_TARGET_NAME})

include(CTest)
include(GoogleTest)

# Automatically discover all GoogleTest test cases in the greeter binary
gtest_discover_tests(${STDAC_TEST_TARGET_NAME}
    # Optional: specify a WORKING_DIRECTORY or other properties
)

#
# Post build actions
#
set(STDAC_TEST_CONFIG_FILENAME stdac-test.conf)
set(STDAC_TEST_CONFIG_FILEPATH ${CMAKE_CURRENT_SOURCE_DIR}/tests/${STDAC_TEST_CONFIG_FILENAME})
# CMake configuration-time checks: run CMake again to reconfigure e.g. after creating test config file
if(EXISTS "${STDAC_TEST_CONFIG_FILEPATH}")
    add_custom_command(
        TARGET ${STDAC_TEST_TARGET_NAME}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "${STDAC_TEST_CONFIG_FILEPATH}" "${CMAKE_BINARY_DIR}/${STDAC_TEST_CONFIG_FILENAME}"
    )
else()
    message(WARNING "Test configuration file not found: ${STDAC_TEST_CONFIG_FILENAME}")
endif()



