cmake_minimum_required(VERSION 3.24)
project(poisson_sparse LANGUAGES CXX CUDA)

include(../../cmake/SourceEncoding.cmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CUDAToolkit REQUIRED)

add_executable(poisson
    src/main.cpp
    src/build_laplacian.cpp
    src/poisson_solver.cu
)

target_include_directories(poisson PRIVATE include)
target_link_libraries(poisson PRIVATE CUDA::cusparse CUDA::cusolver)
