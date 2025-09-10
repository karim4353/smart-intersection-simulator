
#pragma once
#include <vector>
#include <memory>
#include <chrono>
#include "Intersection.h"
#include "TrafficController.h"
#include "Config.h"

// Simulation engine: owns intersections and steps them forward.
class Simulation {
public:
    Simulation(const Config &cfg);

    void add_intersection(const Intersection &i);
    void set_controller(std::shared_ptr<TrafficController> c);
    void step(int step_index); // advance one step
    void snapshot(int step_index) const;

    size_t size() const { return intersections.size(); }

private:
    Config config;
    std::vector<Intersection> intersections;
    std::shared_ptr<TrafficController> controller;
};
