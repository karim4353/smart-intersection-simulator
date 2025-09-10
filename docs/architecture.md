
# Architecture

Modules:
- `src/` - contains simulation engine, controller example, IO, and MPI wrapper.
- `cuda/` - device kernels and host wrappers (compile guarded by USE_CUDA).
- `include/` - public headers defining Intersection, Vehicle, Controllers, Config.
- `third_party/` - place single-file dependencies (e.g. json.hpp).

Data flow:
1. main loads intersections -> constructs Simulation.
2. Simulation::step runs per-intersection updates in parallel (OpenMP).
3. Optionally, a CUDA batch path updates per-vehicle/state arrays.
4. Optionally, an MPIWrapper partitions the domain and exchanges boundary info.

Performance notes:
- Profile CPU hotspots (Simulation::step) with perf.
- For GPU: minimize host-device transfers; batch many vehicles per kernel.
- For MPI: balance partitions by vehicle count and monitor communication costs.
