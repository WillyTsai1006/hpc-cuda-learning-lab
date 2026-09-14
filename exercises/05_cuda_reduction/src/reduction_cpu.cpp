#include "reduction.hpp"

#include <stdexcept>

float reduce_cpu(const std::vector<float>& values) {
    (void)values;
    // TODO：建立 CPU 參考結果，並思考浮點加法順序造成的誤差。
    throw std::runtime_error("reduce_cpu 尚未實作");
}
