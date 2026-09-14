#include "poisson.hpp"

#include <exception>
#include <iostream>
#include <vector>

int main() {
    constexpr int nx = 32;
    constexpr int ny = 32;

    try {
        CsrMatrix matrix = build_2d_laplacian(nx, ny);
        std::vector<double> b(matrix.rows, 1.0);
        std::vector<double> x = solve_poisson_cuda(matrix, b);

        std::cout << "unknowns=" << matrix.rows << "\n";
        std::cout << "nnz=" << matrix.values.size() << "\n";
        std::cout << "residual_norm=" << residual_norm(matrix, x, b) << "\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\n";
        std::cerr << "請先完成缺少的步驟，再重新執行。\n";
        return 2;
    }

    return 0;
}
