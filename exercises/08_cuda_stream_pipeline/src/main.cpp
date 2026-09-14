#include "pipeline.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        const PipelineResult sequential = run_sequential_pipeline(1 << 24);
        const PipelineResult streamed = run_streamed_pipeline(1 << 24, 4);
        std::cout << "sequential_total_ms=" << sequential.total_ms << "\n";
        std::cout << "streamed_total_ms=" << streamed.total_ms << "\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << "\n";
        std::cerr << "請先完成 sequential pipeline，再加入 streams。\n";
        return 2;
    }

    return 0;
}
