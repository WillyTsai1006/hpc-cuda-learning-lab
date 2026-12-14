cmake_minimum_required(VERSION 3.24)
project(mpi_distributed_stencil LANGUAGES CXX)

include(../../cmake/SourceEncoding.cmake)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(MPI REQUIRED)

add_executable(mpi_stencil
    src/main.cpp
    src/distributed_stencil.cpp
)

target_include_directories(mpi_stencil PRIVATE include)
target_link_libraries(mpi_stencil PRIVATE MPI::MPI_CXX)
