#pragma once

#include <vector>

struct CsrMatrix {
    int rows = 0;
    int cols = 0;
    std::vector<int> row_offsets;
    std::vector<int> col_indices;
    std::vector<double> values;
};

CsrMatrix build_2d_laplacian(int nx, int ny);

std::vector<double> cpu_spmv(const CsrMatrix& matrix,
                             const std::vector<double>& x);

double residual_norm(const CsrMatrix& matrix,
                     const std::vector<double>& x,
                     const std::vector<double>& b);

std::vector<double> solve_poisson_cuda(const CsrMatrix& matrix,
                                       const std::vector<double>& b);
