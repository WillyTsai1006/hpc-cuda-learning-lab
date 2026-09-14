#pragma once

#include <vector>

struct StencilConfig {
    int nx = 1024;
    int ny = 1024;
    int steps = 100;
    float alpha = 0.1f;
};

void run_cpu_heat_step(const std::vector<float>& current,
                       std::vector<float>& next,
                       int nx,
                       int ny,
                       float alpha);

void run_cuda_heat_solver(const std::vector<float>& input,
                          std::vector<float>& output,
                          const StencilConfig& config);

float max_abs_diff(const std::vector<float>& a, const std::vector<float>& b);
