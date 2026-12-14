cmake_minimum_required(VERSION 3.24)
project(cuda_environment_smoke LANGUAGES CUDA)

include(../../cmake/SourceEncoding.cmake)

add_executable(cuda_smoke smoke.cu)
set_target_properties(cuda_smoke PROPERTIES CUDA_STANDARD 17 CUDA_STANDARD_REQUIRED ON)
target_compile_options(cuda_smoke PRIVATE $<$<COMPILE_LANGUAGE:CUDA>:-lineinfo>)

enable_testing()
add_test(NAME cuda_smoke COMMAND cuda_smoke)
