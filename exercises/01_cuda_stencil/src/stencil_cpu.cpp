#include "stencil.hpp"

#include <algorithm>
#include <cmath>

void run_cpu_heat_step(const std::vector<float>& current,
                       std::vector<float>& next,
                       int nx,
                       int ny,
                       float alpha) {
    // TODO：先完成 CPU 參考實作。
    // 邊界格點維持固定，只更新內部格點。
    next = current;
}

float max_abs_diff(const std::vector<float>& a, const std::vector<float>& b) {
    float diff = 0.0f;
    for (size_t i = 0; i < a.size(); ++i) {
        diff = std::max(diff, std::fabs(a[i] - b[i]));
    }
    return diff;
}
