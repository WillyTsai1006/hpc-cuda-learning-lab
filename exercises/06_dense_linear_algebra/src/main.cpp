#include "dense.hpp"

#include <exception>
#include <iostream>

int main() {
    DenseMatrix a{2, 2, {1.0, 2.0, 3.0, 5.0}};
    DenseMatrix b{2, 2, {7.0, 11.0, 13.0, 17.0}};

    try {
        const DenseMatrix cpu = gemm_cpu(a, b);
        const DenseMatrix gpu = gemm_cublas(a, b);
        const std::vector<double> x = solve_dense_cuda(a, {1.0, 2.0});
        std::cout << "gemm_max_abs_diff=" << max_abs_diff(cpu, gpu) << "\n";
        std::cout << "solution_size=" << x.size() << "\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\n";
        std::cerr << "請先完成 CPU GEMM，再呼叫 cuBLAS。\n";
        return 2;
    }

    return 0;
}
