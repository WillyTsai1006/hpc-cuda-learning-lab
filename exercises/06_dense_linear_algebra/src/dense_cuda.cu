#include "dense.hpp"

#include <stdexcept>

DenseMatrix gemm_cublas(const DenseMatrix& a, const DenseMatrix& b) {
    (void)a;
    (void)b;
    // TODO：配置 device matrix，建立 cuBLAS handle，並呼叫 GEMM。
    // TODO：處理 cuBLAS column-major convention，不要靠轉置巧合通過測試。
    throw std::runtime_error("gemm_cublas 尚未實作");
}

std::vector<double> solve_dense_cuda(const DenseMatrix& a,
                                     const std::vector<double>& b) {
    (void)a;
    (void)b;
    // TODO：使用 cuSOLVER LU factorization 與 solve。
    // TODO：檢查 solver info，並以 residual 驗證解。
    throw std::runtime_error("solve_dense_cuda 尚未實作");
}
