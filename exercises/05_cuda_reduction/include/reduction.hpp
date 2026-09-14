#pragma once

#include <vector>

float reduce_cpu(const std::vector<float>& values);
float reduce_cuda(const std::vector<float>& values);
float reduce_cub(const std::vector<float>& values);
