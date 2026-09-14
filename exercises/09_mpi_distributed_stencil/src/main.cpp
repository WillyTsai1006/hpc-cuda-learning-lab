#include "distributed_stencil.hpp"

#include <mpi.h>

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank = 0;
    int ranks = 1;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &ranks);

    int exit_code = 0;
    try {
        DomainSlice slice = create_domain_slice(1024, 1024, rank, ranks);
        exchange_halos(slice, 1024);
        update_interior(slice, 1024);
    } catch (const std::exception& error) {
        std::cerr << "rank=" << rank << " error=" << error.what() << "\n";
        exit_code = 2;
    }

    MPI_Finalize();
    return exit_code;
}
