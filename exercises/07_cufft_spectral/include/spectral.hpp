#pragma once

#include <complex>
#include <vector>

std::vector<std::complex<float>> dft_reference(const std::vector<float>& signal);
std::vector<float> cufft_round_trip(const std::vector<float>& signal);
float max_abs_diff(const std::vector<float>& a, const std::vector<float>& b);
