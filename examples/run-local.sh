
#!/usr/bin/env bash
set -e
mkdir -p build
cmake -S . -B build
cmake --build build -- -j
echo "Running CPU-only demo..."
./build/sim-run
if [ -x "$(command -v nvcc)" ]; then
  echo "CUDA detected: building GPU-enabled target..."
  cmake -S . -B build -DUSE_CUDA=ON
  cmake --build build -- -j
  ./build/sim-run
fi
