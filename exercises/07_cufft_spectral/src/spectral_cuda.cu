#include "spectral.hpp"

#include <stdexcept>

std::vector<float> cufft_round_trip(const std::vector<float>& signal) {
    (void)signal;
    // TODO：建立 R2C 與 C2R plan，執行 forward/inverse transform。
    // TODO：套用 inverse normalization，並將結果複製回 host。
    // TODO：先正確管理 plan lifecycle，再加入 plan reuse benchmark。
    throw std::runtime_error("cufft_round_trip 尚未實作");
}
