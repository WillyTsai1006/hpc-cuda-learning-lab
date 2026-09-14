#include "stencil.hpp"

#include <iostream>
#include <vector>

int main() {
    StencilConfig config;
    std::vector<float> initial(config.nx * config.ny, 0.0f);
    std::vector<float> cpu(config.nx * config.ny, 0.0f);
    std::vector<float> gpu(config.nx * config.ny, 0.0f);

    initial[(config.ny / 2) * config.nx + (config.nx / 2)] = 1.0f;

    cpu = initial;
    for (int step = 0; step < config.steps; ++step) {
        std::vector<float> next = cpu;
        run_cpu_heat_step(cpu, next, config.nx, config.ny, config.alpha);
        cpu.swap(next);
    }

    try {
        run_cuda_heat_solver(initial, gpu, config);
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\n";
        std::cerr << "請先實作 CUDA solver，再重新執行。\n";
        return 2;
    }

    std::cout << "max_abs_diff=" << max_abs_diff(cpu, gpu) << "\n";
    return 0;
}
