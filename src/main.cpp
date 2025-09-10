
#include <iostream>
#include <vector>
#include <memory>
#include <filesystem>
#include "Simulation.h"
#include "Config.h"

// forward declarations
std::vector<Intersection> load_intersections(const std::string &path);
std::shared_ptr<TrafficController> make_simple_controller();

namespace fs = std::filesystem;

int main(int argc, char **argv) {
    Config cfg;
    // basic CLI flags
    for (int i=1;i<argc;++i) {
        std::string a = argv[i];
        if (a=="-m" && i+1<argc && std::string(argv[i+1])=="mpi") cfg.use_mpi = true;
    }

    // create out directory
    fs::create_directories("out");

    // load intersections
    auto intersections = load_intersections("examples/intersections.json");
    std::cout << "[INFO] Loaded " << intersections.size() << " intersections.\n";

    Simulation sim(cfg);
    for (auto &it : intersections) sim.add_intersection(it);

    sim.set_controller(make_simple_controller());

    // main loop
    int steps = 20;
    for (int s=0;s<steps;++s) {
        sim.step(s);
    }
    return 0;
}
