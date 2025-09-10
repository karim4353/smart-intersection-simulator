
#include "../include/Intersection.h"
#include <cassert>
#include <iostream>

int main() {
    Intersection it("T1", 2, 5);
    it.update_state(-2);
    assert(it.vehicle_count == 3);
    it.update_state(-10);
    assert(it.vehicle_count == 0); // clamps at 0
    std::cout << "Intersection tests passed\n";
    return 0;
}
