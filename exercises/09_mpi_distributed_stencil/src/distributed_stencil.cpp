#include "distributed_stencil.hpp"

#include <stdexcept>

DomainSlice create_domain_slice(int global_rows, int cols, int rank, int ranks) {
    (void)global_rows;
    (void)cols;
    (void)rank;
    (void)ranks;
    // TODO：處理 global_rows 無法被 ranks 整除的情況。
    // TODO：為上下 halo row 配置空間並設定 neighbor rank。
    throw std::runtime_error("create_domain_slice 尚未實作");
}

void exchange_halos(DomainSlice& slice, int cols) {
    (void)slice;
    (void)cols;
    // TODO：先用 MPI_Sendrecv 完成正確版本。
    // TODO：再改成 MPI_Irecv/MPI_Isend，並等待所有 request 完成。
    throw std::runtime_error("exchange_halos 尚未實作");
}

void update_interior(DomainSlice& slice, int cols) {
    (void)slice;
    (void)cols;
    // TODO：只更新本 rank 擁有的 interior rows，不覆寫 halo。
    throw std::runtime_error("update_interior 尚未實作");
}
