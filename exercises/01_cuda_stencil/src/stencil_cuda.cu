#include "stencil.hpp"

#include <stdexcept>

__global__ void heat_step_global_kernel(const float* current,
                                        float* next,
                                        int nx,
                                        int ny,
                                        float alpha) {
    // TODO：將 thread/block 索引對應到 x/y。
    // TODO：保持邊界值不變。
    // TODO：對內部格點套用 5-point heat stencil。
}

void run_cuda_heat_solver(const std::vector<float>& input,
                          std::vector<float>& output,
                          const StencilConfig& config) {
    (void)input;
    (void)output;
    (void)config;

    // TODO：配置 device buffer。
    // TODO：將 input 複製到 device。
    // TODO：執行 heat_step_global_kernel 共 config.steps 次。
    // TODO：將結果複製回 output。
    // TODO：在每個 CUDA API call 後加入錯誤檢查。
    throw std::runtime_error("run_cuda_heat_solver 尚未實作");
}
