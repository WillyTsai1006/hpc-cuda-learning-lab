#include "multigpu.hpp"

#include <stdexcept>

BenchmarkResult run_single_gpu_baseline(const BenchmarkConfig& config,
                                        std::vector<float>& output) {
    (void)config;
    (void)output;

    // TODO：實作 single-GPU stencil baseline。
    // 重用練習 01 已驗證的邏輯，但保持這個檔案精簡。
    throw std::runtime_error("run_single_gpu_baseline 尚未實作");
}
