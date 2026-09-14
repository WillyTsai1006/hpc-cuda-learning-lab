#pragma once

#include <vector>

struct DomainSlice {
    int global_begin = 0;
    int local_rows = 0;
    int top_rank = -1;
    int bottom_rank = -1;
    std::vector<double> values;
};

DomainSlice create_domain_slice(int global_rows, int cols, int rank, int ranks);
void exchange_halos(DomainSlice& slice, int cols);
void update_interior(DomainSlice& slice, int cols);
