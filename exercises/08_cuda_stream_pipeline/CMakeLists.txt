cmake_minimum_required(VERSION 3.24)
project(cuda_stream_pipeline LANGUAGES CXX CUDA)

include(../../cmake/SourceEncoding.cmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cuda_stream_pipeline
    src/main.cpp
    src/pipeline.cu
)

target_include_directories(cuda_stream_pipeline PRIVATE include)
