#include "spectral.hpp"

#include <stdexcept>

std::vector<std::complex<float>> dft_reference(const std::vector<float>& signal) {
    (void)signal;
    // TODO：只為小型輸入實作 O(N^2) DFT，作為 correctness oracle。
    throw std::runtime_error("dft_reference 尚未實作");
}

float max_abs_diff(const std::vector<float>& a, const std::vector<float>& b) {
    (void)a;
    (void)b;
    // TODO：檢查大小並計算最大絕對誤差。
    throw std::runtime_error("max_abs_diff 尚未實作");
}
