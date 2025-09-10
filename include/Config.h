
#pragma once
#include <string>

// Simple configuration holder. Hook up to a JSON parser or CLI.
struct Config {
    int steps = 100;
    double dt = 1.0; // seconds per step
    int snapshot_interval = 10;
    bool use_mpi = false;
    bool use_cuda = false;
    // TODO: add file paths, logging levels, profiling toggles, etc.
};
