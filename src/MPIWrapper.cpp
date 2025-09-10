
#include <iostream>
#ifdef USE_MPI
#include <mpi.h>
#endif

// Minimal MPI wrapper. When compiled with -DUSE_MPI=ON this will show
// how to initialize and finalize MPI and provide places to do domain exchange.
namespace MPIWrapper {
    void init(int argc, char **argv) {
    #ifdef USE_MPI
        MPI_Init(&argc, &argv);
        int rank; MPI_Comm_rank(MPI_COMM_WORLD, &rank);
        std::cout << "[MPI] Hello from rank " << rank << "\n";
    #else
        (void)argc; (void)argv;
        std::cout << "[MPI] MPI disabled at compile time.\n";
    #endif
    }

    void finalize() {
    #ifdef USE_MPI
        MPI_Finalize();
    #else
        std::cout << "[MPI] finalize (no-op)\n";
    #endif
    }

    // Example function showing a stub for domain partition exchange.
    void exchange_boundaries() {
    #ifdef USE_MPI
        // TODO: implement non-blocking sends/receives for partition borders
        std::cout << "[MPI] exchange_boundaries (stub)\n";
    #else
        // no-op when MPI is not available
    #endif
    }
}
