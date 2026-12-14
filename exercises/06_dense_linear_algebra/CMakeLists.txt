cmake_minimum_required(VERSION 3.24)
project(dense_linear_algebra LANGUAGES CXX CUDA)

include(../../cmake/SourceEncoding.cmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CUDAToolkit REQUIRED)

add_executable(dense_linear_algebra
    src/main.cpp
    src/dense_cpu.cpp
    src/dense_cuda.cu
)

target_include_directories(dense_linear_algebra PRIVATE include)
target_link_libraries(dense_linear_algebra PRIVATE CUDA::cublas CUDA::cusolver)
