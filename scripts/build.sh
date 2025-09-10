
#!/usr/bin/env bash
set -e
echo "Auto-detecting CUDA and MPI..."
USE_CUDA=OFF
USE_MPI=OFF
if command -v nvcc >/dev/null 2>&1; then
  USE_CUDA=ON
  echo "Found nvcc -> enabling CUDA"
fi
if command -v mpirun >/dev/null 2>&1; then
  USE_MPI=ON
  echo "Found mpirun -> enabling MPI"
fi
mkdir -p build
cmake -S . -B build -DUSE_CUDA=${USE_CUDA} -DUSE_MPI=${USE_MPI}
cmake --build build -- -j
echo "Build finished. Binary at build/sim-run"
