
#include "Intersection.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

// Minimal, robust "parser" for our controlled examples/intersections.json format.
// This is intentionally tiny: it reads objects with fields id, lanes, vehicles.
// For production, replace with nlohmann::json (single-header provided in third_party/)
std::vector<Intersection> load_intersections(const std::string &path) {
    std::vector<Intersection> result;
    std::ifstream ifs(path);
    if (!ifs) {
        std::cerr << "[WARN] Could not open " << path << ", using default sample\n";
        result.emplace_back("I1", 2, 5);
        result.emplace_back("I2", 3, 3);
        result.emplace_back("I3", 1, 1);
        return result;
    }

    // Very small ad-hoc parser for the example JSON we ship.
    std::string line;
    std::string cur_id;
    int lanes = 0, vehicles = 0;
    while (std::getline(ifs, line)) {
        auto trim = [](std::string s) {
            size_t a = s.find_first_not_of(" \t\r\n");
            if (a==std::string::npos) return std::string();
            size_t b = s.find_last_not_of(" \t\r\n,");
            return s.substr(a, b-a+1);
        };
        line = trim(line);
        if (line.find("\"id\"") == 0) {
            auto p = line.find(':');
            cur_id = trim(line.substr(p+1));
            // strip quotes
            if (!cur_id.empty() && cur_id.front() == '\"') cur_id = cur_id.substr(1, cur_id.size()-2);
        } else if (line.find("\"lanes\"") == 0) {
            auto p = line.find(':');
            lanes = std::stoi(trim(line.substr(p+1)));
        } else if (line.find("\"initial_vehicles\"") == 0) {
            auto p = line.find(':');
            vehicles = std::stoi(trim(line.substr(p+1)));
        } else if (line == "}," || line == "}") {
            if (!cur_id.empty()) {
                result.emplace_back(cur_id, lanes, vehicles);
                cur_id.clear();
                lanes = vehicles = 0;
            }
        }
    }
    return result;
}
