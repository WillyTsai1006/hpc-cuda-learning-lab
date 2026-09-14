#include "dense.hpp"

#include <stdexcept>

DenseMatrix gemm_cpu(const DenseMatrix& a, const DenseMatrix& b) {
    (void)a;
    (void)b;
    // TODO：驗證 shape，並實作小型 CPU GEMM 參考版本。
    // TODO：明確記錄 values 使用 row-major 或 column-major。
    throw std::runtime_error("gemm_cpu 尚未實作");
}

double max_abs_diff(const DenseMatrix& a, const DenseMatrix& b) {
    (void)a;
    (void)b;
    // TODO：先驗證 shape，再計算最大絕對誤差。
    throw std::runtime_error("max_abs_diff 尚未實作");
}
