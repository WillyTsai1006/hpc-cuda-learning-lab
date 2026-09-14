#include "multigpu.hpp"

#include <exception>
#include <iostream>
#include <vector>

int main() {
    BenchmarkConfig config;
    std::vector<float> single;
    std::vector<float> multi;

    try {
        const BenchmarkResult single_result = run_single_gpu_baseline(config, single);
        const BenchmarkResult multi_result = run_multigpu_halo_benchmark(config, multi);

        std::cout << "single_total_ms=" << single_result.total_ms << "\n";
        std::cout << "multi_compute_ms=" << multi_result.compute_ms << "\n";
        std::cout << "multi_communication_ms=" << multi_result.communication_ms << "\n";
        std::cout << "multi_total_ms=" << multi_result.total_ms << "\n";
        std::cout << "max_abs_diff=" << max_abs_diff(single, multi) << "\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\n";
        std::cerr << "請先完成缺少的 benchmark 步驟，再重新執行。\n";
        return 2;
    }

    return 0;
}
