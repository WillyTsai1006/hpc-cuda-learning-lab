cmake_minimum_required(VERSION 3.24)
project(cufft_spectral LANGUAGES CXX CUDA)

include(../../cmake/SourceEncoding.cmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CUDAToolkit REQUIRED)

add_executable(cufft_spectral
    src/main.cpp
    src/spectral_cpu.cpp
    src/spectral_cuda.cu
)

target_include_directories(cufft_spectral PRIVATE include)
target_link_libraries(cufft_spectral PRIVATE CUDA::cufft)
