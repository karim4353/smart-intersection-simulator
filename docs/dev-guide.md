
# Developer Guide

Adding controllers:
- Implement `TrafficController` and implement `control(Intersection&, double)`.
- Register the controller in `main.cpp` or via a plugin system.

Logging and visualization:
- Snapshots are written to `out/` as JSON — consume with Python/JS visualization.
- Add CSV exporters under `src/io_export.cpp`.

Testing:
- Keep unit tests small and dependency-free. See `tests/` for an example.

Performance extensions:
- Replace the simple intersection vehicle_count with per-vehicle vectors and offload to CUDA.
- Use MPI to partition large networks and exchange boundary vehicle lists.
