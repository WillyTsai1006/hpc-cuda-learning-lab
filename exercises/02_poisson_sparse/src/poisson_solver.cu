#include "poisson.hpp"

#include <stdexcept>

std::vector<double> solve_poisson_cuda(const CsrMatrix& matrix,
                                       const std::vector<double>& b) {
    (void)matrix;
    (void)b;

    // TODO：配置 device CSR arrays。
    // TODO：先從驗證 cuSPARSE SpMV 開始。
    // TODO：確認 SpMV 正確後，再加入 solver 流程。
    // TODO：求解後回報 residual_norm。
    throw std::runtime_error("solve_poisson_cuda 尚未實作");
}
