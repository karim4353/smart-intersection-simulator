
#pragma once
#include <vector>
#include <memory>
#include "Intersection.h"

// Abstract interface for traffic signal controllers (rule-based, RL, etc.)
class TrafficController {
public:
    virtual ~TrafficController() = default;

    // Called each simulation step with a reference to the intersection(s) to control.
    virtual void control(Intersection &intersection, double sim_time) = 0;
};
