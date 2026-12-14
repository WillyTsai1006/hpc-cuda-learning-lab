cmake_minimum_required(VERSION 3.24)
project(multigpu_benchmark LANGUAGES CXX CUDA)

include(../../cmake/SourceEncoding.cmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(multigpu_benchmark
    src/main.cpp
    src/single_gpu_baseline.cu
    src/multigpu_halo.cu
)

target_include_directories(multigpu_benchmark PRIVATE include)
