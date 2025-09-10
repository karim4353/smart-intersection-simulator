
#include "Simulation.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

#ifdef _OPENMP
#include <omp.h>
#endif

#ifdef USE_CUDA
// Forward declaration of CUDA batch update wrapper
void cuda_batch_update(int *vehicle_counts, int n);
#endif

Simulation::Simulation(const Config &cfg) : config(cfg) {}

void Simulation::add_intersection(const Intersection &i) {
    intersections.push_back(i);
}

void Simulation::set_controller(std::shared_ptr<TrafficController> c) {
    controller = c;
}

void Simulation::step(int step_index) {
    // Example: use OpenMP to parallelize per-intersection computations
    auto t0 = std::chrono::high_resolution_clock::now();
    size_t n = intersections.size();

    // Prepare data for possible CUDA path
#ifdef USE_CUDA
    // If CUDA enabled, we prepare arrays and call CUDA kernels for vehicle updates.
    // For this minimal example we create a temporary array.
    std::vector<int> counts(n);
    for (size_t i=0;i<n;++i) counts[i] = intersections[i].vehicle_count;
    cuda_batch_update(counts.data(), (int)n);
    // Copy back the (stubbed) results
    for (size_t i=0;i<n;++i) {
        intersections[i].update_state(0); // no-op in stub, but shows where to integrate
    }
#else
    // CPU path: parallel loop over intersections
    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < (int)n; ++i) {
        // Each thread can run controller logic and update intersection
        if (controller) controller->control(intersections[i], step_index * config.dt);
        // Minimal placeholder simulation: vehicles leave randomly
        int delta = -((int)(i % 2)); // deterministic small change for demo
        intersections[i].update_state(delta);
    }
#endif

    auto t1 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> dt = t1 - t0;
    std::cout << "[INFO] Step " << step_index << " - simulated " << n
              << " intersections in " << dt.count() << "s\n";

    if (step_index % config.snapshot_interval == 0) {
        snapshot(step_index);
    }
}

void Simulation::snapshot(int step_index) const {
    std::ostringstream fname;
    fname << "out/snapshot_" << std::setw(3) << std::setfill('0') << step_index << ".json";
    std::ofstream ofs(fname.str());
    if (!ofs) {
        std::cerr << "[WARN] Could not write snapshot " << fname.str() << "\n";
        return;
    }
    ofs << "{ \"step\": " << step_index << ", \"intersections\": [\n";
    for (size_t i=0;i<intersections.size();++i) {
        const auto &it = intersections[i];
        std::lock_guard<std::mutex> lk(it.mtx);
        ofs << "  { \"id\": \"" << it.id << "\", \"lanes\": " << it.lane_count
            << ", \"vehicles\": " << it.vehicle_count << " }";
        if (i+1<intersections.size()) ofs << ",";
        ofs << "\n";
    }
    ofs << "]}\n";
    std::cout << "[INFO] Wrote snapshot to " << fname.str() << "\n";
}
