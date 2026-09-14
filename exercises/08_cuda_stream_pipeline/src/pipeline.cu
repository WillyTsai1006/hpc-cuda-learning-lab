#include "pipeline.hpp"

#include <stdexcept>

__global__ void transform_kernel(const float* input, float* output, std::size_t count) {
    // TODO：實作每個元素互相獨立的簡單 transform。
}

PipelineResult run_sequential_pipeline(std::size_t count) {
    (void)count;
    // TODO：使用 blocking H2D -> kernel -> D2H 建立 baseline。
    throw std::runtime_error("run_sequential_pipeline 尚未實作");
}

PipelineResult run_streamed_pipeline(std::size_t count, int streams) {
    (void)count;
    (void)streams;
    // TODO：配置 pinned host memory，將資料切成 chunks。
    // TODO：每個 stream 執行 async H2D -> kernel -> async D2H。
    // TODO：使用 event 表達 dependency，避免不必要的 device-wide sync。
    throw std::runtime_error("run_streamed_pipeline 尚未實作");
}
