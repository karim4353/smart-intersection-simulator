
#!/usr/bin/env bash
echo "CPU profiling (perf):"
echo "  perf record -g ./build/sim-run"
echo "CUDA profiling (nsys):"
echo "  nsys profile --output=profile ./build/sim-run"
echo "Adjust commands to your environment and tools."
