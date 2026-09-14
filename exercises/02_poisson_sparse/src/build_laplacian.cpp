#include "poisson.hpp"

#include <cmath>
#include <stdexcept>

CsrMatrix build_2d_laplacian(int nx, int ny) {
    (void)nx;
    (void)ny;

    // TODO：為 5-point Laplacian 建立 CSR matrix。
    // 一開始讓每個 grid cell 對應一個未知數。
    // 自行決定邊界條件，並記錄在 notes.md。
    throw std::runtime_error("build_2d_laplacian 尚未實作");
}

std::vector<double> cpu_spmv(const CsrMatrix& matrix,
                             const std::vector<double>& x) {
    std::vector<double> y(matrix.rows, 0.0);

    // TODO：實作 CSR SpMV：
    // 對每個 row 累加 values[k] * x[col_indices[k]]。
    return y;
}

double residual_norm(const CsrMatrix& matrix,
                     const std::vector<double>& x,
                     const std::vector<double>& b) {
    const std::vector<double> ax = cpu_spmv(matrix, x);
    double sum = 0.0;

    for (int i = 0; i < matrix.rows; ++i) {
        const double r = b[i] - ax[i];
        sum += r * r;
    }

    return std::sqrt(sum);
}
