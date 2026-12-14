cmake_minimum_required(VERSION 3.24)
project(cuda_stencil LANGUAGES CXX CUDA)

include(../../cmake/SourceEncoding.cmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(stencil
    src/main.cpp
    src/stencil_cpu.cpp
    src/stencil_cuda.cu
)

target_include_directories(stencil PRIVATE include)
