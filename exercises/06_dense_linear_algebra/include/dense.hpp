#pragma once

#include <vector>

struct DenseMatrix {
    int rows = 0;
    int cols = 0;
    std::vector<double> values;
};

DenseMatrix gemm_cpu(const DenseMatrix& a, const DenseMatrix& b);
DenseMatrix gemm_cublas(const DenseMatrix& a, const DenseMatrix& b);
std::vector<double> solve_dense_cuda(const DenseMatrix& a,
                                     const std::vector<double>& b);
double max_abs_diff(const DenseMatrix& a, const DenseMatrix& b);
