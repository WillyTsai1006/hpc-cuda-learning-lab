#include "reduction.hpp"

#include <stdexcept>

ReductionResult run_serial_sum(const std::vector<double>& values) {
    (void)values;
    // TODO：實作 serial sum，並使用穩定時鐘計時。
    throw std::runtime_error("run_serial_sum 尚未實作");
}

ReductionResult run_openmp_sum(const std::vector<double>& values, int threads) {
    (void)values;
    (void)threads;
    // TODO：使用 OpenMP reduction，避免 shared accumulator data race。
    // TODO：比較 static、dynamic scheduling，但不要預設 dynamic 會更快。
    throw std::runtime_error("run_openmp_sum 尚未實作");
}
