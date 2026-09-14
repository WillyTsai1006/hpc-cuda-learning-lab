#include "reduction.hpp"

#include <stdexcept>

__global__ void reduce_shared_kernel(const float* input, float* partial, int count) {
    // TODO：每個 block 產生一個 partial sum。
    // TODO：處理 count 不是 block size 倍數的情況。
    // TODO：正確放置 __syncthreads()，避免 divergent barrier。
}

float reduce_cuda(const std::vector<float>& values) {
    (void)values;
    // TODO：配置 memory、執行一或多階段 reduction，並回傳結果。
    throw std::runtime_error("reduce_cuda 尚未實作");
}

float reduce_cub(const std::vector<float>& values) {
    (void)values;
    // TODO：使用 CUB DeviceReduce 建立 library baseline。
    throw std::runtime_error("reduce_cub 尚未實作");
}
