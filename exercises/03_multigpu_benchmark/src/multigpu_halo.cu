#include "multigpu.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

BenchmarkResult run_multigpu_halo_benchmark(const BenchmarkConfig& config,
                                            std::vector<float>& output) {
    (void)config;
    (void)output;

    // TODO：查詢可用的 GPU 數量。
    // TODO：將 rows 分配到不同 GPU。
    // TODO：為每個 subdomain 配置包含 halo rows 的空間。
    // TODO：使用 cudaMemcpyPeerAsync 或 staged copy 交換 halo rows。
    // TODO：分別測量運算與通訊時間。
    throw std::runtime_error("run_multigpu_halo_benchmark 尚未實作");
}

float max_abs_diff(const std::vector<float>& a, const std::vector<float>& b) {
    float diff = 0.0f;
    for (size_t i = 0; i < a.size(); ++i) {
        diff = std::max(diff, std::fabs(a[i] - b[i]));
    }
    return diff;
}
