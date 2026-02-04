cmake_minimum_required(VERSION 3.15)

project(libTMS LANGUAGES CXX)

add_library(libTMS INTERFACE
        include/bit_buffer.h
        ../tests/bit_buffer_test.cpp
        include/decompressor.h)

target_include_directories(libTMS
        INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(libTMS INTERFACE cxx_std_14)

target_compile_definitions(libTMS
        INTERFACE
)
