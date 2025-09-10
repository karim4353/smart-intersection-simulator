
#pragma once
#include <string>
#include <vector>
#include <mutex>

// Represents a simplified intersection state and sensors
// Extend this class with lane geometry, phase timing, sensors, etc.
class Intersection {
public:
    std::string id;
    int lane_count = 0;
    int vehicle_count = 0;

    // A simple mutex to guard concurrent updates to this intersection's state
    mutable std::mutex mtx;

    Intersection() = default;
    Intersection(const std::string &id_, int lanes, int vehicles)
        : id(id_), lane_count(lanes), vehicle_count(vehicles) {}

    // Thread-safe update: called by the simulation loop
    void update_state(int delta) {
        std::lock_guard<std::mutex> lk(mtx);
        vehicle_count += delta;
        if (vehicle_count < 0) vehicle_count = 0;
    }

    // Serialize to a simple JSON-like string (used for snapshot export)
    std::string to_json() const;
};
