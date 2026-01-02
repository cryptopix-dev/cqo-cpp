#include "../include/cqo.hpp"
#include <iostream>
#include <cmath>

int main() {
    std::cout << "--- CQO C++ Validation ---" << std::endl;

    cqo::ChromaticState state(1, 0, 0);
    std::cout << "Initial State: [" << state.vector[0] << ", " << state.vector[1] << ", " << state.vector[2] << "]" << std::endl;

    double shear = state.interact(0.5);
    std::cout << "Applying Shear(0.5)..." << std::endl;
    std::cout << "New State:     [" << state.vector[0] << ", " << state.vector[1] << ", " << state.vector[2] << "]" << std::endl;
    std::cout << "Shear Metric:  " << shear << std::endl;

    if (std::abs(shear - 0.4794) < 0.001) {
        std::cout << "PASS: Math matches expected ontology." << std::endl;
    } else {
        std::cout << "FAIL: Math deviation detected." << std::endl;
    }

    cqo::QuantumSystem sysA("A");
    cqo::QuantumSystem sysB("B");
    sysA.entangle(&sysB);
    
    double corr = sysA.check_correlation();
    std::cout << "Entanglement Check: " << corr << " (Expected ~1.0000)" << std::endl;

    return 0;
}
