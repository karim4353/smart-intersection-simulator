# High-Performance Smart Intersection Simulator

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![CUDA](https://img.shields.io/badge/CUDA-Optional-green.svg)
![MPI](https://img.shields.io/badge/MPI-Optional-green.svg)
![OpenMP](https://img.shields.io/badge/OpenMP-Optional-green.svg)
![License](https://img.shields.io/badge/License-MIT-yellow.svg)

A modular C++17 simulator for smart intersections with optional acceleration using CUDA, MPI, and OpenMP. This project demonstrates high-performance computing techniques for simulating traffic intersections with customizable controllers.

## Table of Contents
- [Overview](#overview)
- [Architecture](#architecture)
- [Installation](#installation)
- [Usage](#usage)
- [Profiling](#profiling)
- [Contributing](#contributing)
- [License](#license)

## Overview
This project provides a framework for simulating smart traffic intersections. It supports parallelization and acceleration through:
- **OpenMP**: Parallelizes per-intersection updates.
- **CUDA**: Optional GPU-accelerated batch updates.
- **MPI**: Optional distributed computing for large-scale simulations.

## Architecture
The simulator is structured as follows:
```
[main.cpp] -> Simulation -> Intersection objects (vector)
                     |-> OpenMP parallel per-intersection step
                     |-> optional CUDA batch update (cuda/kernels.cu)
                     |-> optional MPI partitioning (MPIWrapper)
                     |-> Controllers (TrafficController implementations)
```

## Installation
### Prerequisites
- **CMake** (>= 3.15)
- **C++17** compatible compiler (e.g., GCC, Clang)
- **Optional**: CUDA Toolkit (for GPU acceleration)
- **Optional**: MPI implementation (e.g., OpenMPI, MPICH)
- **Optional**: OpenMP-enabled compiler

### Build (CPU-only)
```bash
cmake -S . -B build && cmake --build build -- -j
./build/sim-run
```

### Build with CUDA
```bash
cmake -S . -B build -DUSE_CUDA=ON && cmake --build build -- -j
./build/sim-run
```

### Build with MPI
```bash
cmake -S . -B build -DUSE_MPI=ON && cmake --build build -- -j
mpirun -np 4 ./build/sim-run -m mpi
```

## Usage
Run the simulator with default settings (CPU-only):
```bash
./build/sim-run
```

Example output:
```
[INFO] Loaded 3 intersections.
[INFO] Step 0 - simulated 3 intersections in 0.00x secs
[INFO] Wrote snapshot to out/snapshot_000.json
...
```

Run with MPI (4 processes):
```bash
mpirun -np 4 ./build/sim-run -m mpi
```

See `docs/` for detailed architecture and developer guides.

## Profiling
Optimize performance using the following tools:
- **CPU**: Use `perf record` and `perf report` on Linux.
- **OpenMP**: Check thread balance and avoid false sharing.
- **CUDA**: Profile kernels with `nsys` or `nvprof`.
- **MPI**: Analyze communication hotspots and domain imbalance.

## Contributing
Contributions are welcome! To contribute:
1. Fork the repository.
2. Create a feature branch (`git checkout -b feature/your-feature`).
3. Commit your changes (`git commit -m "Add your feature"`).
4. Push to the branch (`git push origin feature/your-feature`).
5. Open a pull request.

Please ensure your code follows the project's coding style and includes tests.

## License
This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.