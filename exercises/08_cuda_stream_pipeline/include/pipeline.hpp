#pragma once

#include <cstddef>

struct PipelineResult {
    double transfer_ms = 0.0;
    double compute_ms = 0.0;
    double total_ms = 0.0;
};

PipelineResult run_sequential_pipeline(std::size_t count);
PipelineResult run_streamed_pipeline(std::size_t count, int streams);
