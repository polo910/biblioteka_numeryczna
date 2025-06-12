cmake_minimum_required(VERSION 3.30)
project(biblioteka_numeryczna)

set(CMAKE_CXX_STANDARD 20)


add_library(biblioteka_numeryczna STATIC src/library.cpp)

target_include_directories(biblioteka_numeryczna PUBLIC include)

option(BUILD_EXAMPLES "Build examples" ON)
option(BUILD_TESTS "Build tests" ON)


add_subdirectory(examples)


add_subdirectory(tests)


