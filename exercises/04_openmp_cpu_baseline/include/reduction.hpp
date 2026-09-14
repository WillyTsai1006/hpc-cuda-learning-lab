#pragma once

#include <cstddef>
#include <vector>

struct ReductionResult {
    double sum = 0.0;
    double elapsed_ms = 0.0;
};

ReductionResult run_serial_sum(const std::vector<double>& values);
ReductionResult run_openmp_sum(const std::vector<double>& values, int threads);
