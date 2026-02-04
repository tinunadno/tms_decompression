cmake_minimum_required(VERSION 3.15)

project(TMS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
#set(CMAKE_BUILD_TYPE Release)

add_subdirectory(libTMS)
add_subdirectory(tests)