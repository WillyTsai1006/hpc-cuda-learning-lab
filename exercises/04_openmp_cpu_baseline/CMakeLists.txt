cmake_minimum_required(VERSION 3.24)
project(openmp_cpu_baseline LANGUAGES CXX)

include(../../cmake/SourceEncoding.cmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenMP REQUIRED)

add_executable(openmp_baseline
    src/main.cpp
    src/reduction.cpp
)

target_include_directories(openmp_baseline PRIVATE include)
target_link_libraries(openmp_baseline PRIVATE OpenMP::OpenMP_CXX)
