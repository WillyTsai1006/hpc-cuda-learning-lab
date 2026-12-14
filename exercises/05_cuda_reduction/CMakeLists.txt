cmake_minimum_required(VERSION 3.24)
project(cuda_reduction LANGUAGES CXX CUDA)

include(../../cmake/SourceEncoding.cmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CUDAToolkit REQUIRED)

add_executable(cuda_reduction
    src/main.cpp
    src/reduction_cpu.cpp
    src/reduction_cuda.cu
)

target_include_directories(cuda_reduction PRIVATE include)
target_link_libraries(cuda_reduction PRIVATE CUDA::cudart)
