cmake_minimum_required(VERSION 3.16)
project(biblioteka_numeryczna CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_EXAMPLES "Build examples" ON)
option(BUILD_TESTS "Build tests" ON)

# Visual Studio: polskie znaki w kodzie i stala M_PI
if(MSVC)
    add_compile_options(/utf-8)
    add_compile_definitions(_USE_MATH_DEFINES)
endif()

add_library(biblioteka_numeryczna STATIC src/library.cpp)
target_include_directories(biblioteka_numeryczna PUBLIC include)

if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
