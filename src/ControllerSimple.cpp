
#include "TrafficController.h"
#include <iostream>

// Simple rule-based controller example.
// For production: implement phase timing, sensors, actuations, RL models, etc.
class ControllerSimple : public TrafficController {
public:
    void control(Intersection &intersection, double sim_time) override {
        // Very small demo policy: if vehicles > lanes*2, "clear" one vehicle
        int capacity = intersection.lane_count * 2;
        if (intersection.vehicle_count > capacity) {
            intersection.update_state(-1);
        }
        // TODO: replace with timing, adaptive logic, or ML model inference
    }
};

// Factory function used by main to instantiate the simple controller.
std::shared_ptr<TrafficController> make_simple_controller() {
    return std::make_shared<ControllerSimple>();
}
