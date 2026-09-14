#pragma once

#include <vector>

struct BenchmarkConfig {
    int nx = 4096;
    int ny = 4096;
    int steps = 100;
    int gpus = 2;
};

struct BenchmarkResult {
    double compute_ms = 0.0;
    double communication_ms = 0.0;
    double total_ms = 0.0;
};

BenchmarkResult run_single_gpu_baseline(const BenchmarkConfig& config,
                                        std::vector<float>& output);

BenchmarkResult run_multigpu_halo_benchmark(const BenchmarkConfig& config,
                                            std::vector<float>& output);

float max_abs_diff(const std::vector<float>& a, const std::vector<float>& b);
