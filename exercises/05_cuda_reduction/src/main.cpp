#include "reduction.hpp"

#include <cmath>
#include <exception>
#include <iostream>
#include <vector>

int main() {
    const std::vector<float> values((1 << 20) + 3, 1.0f);

    try {
        const float cpu = reduce_cpu(values);
        const float cuda = reduce_cuda(values);
        const float cub = reduce_cub(values);
        std::cout << "cpu_sum=" << cpu << "\n";
        std::cout << "cuda_abs_diff=" << std::fabs(cpu - cuda) << "\n";
        std::cout << "cub_abs_diff=" << std::fabs(cpu - cub) << "\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\n";
        std::cerr << "請依照 README 的順序完成 reduction。\n";
        return 2;
    }

    return 0;
}
