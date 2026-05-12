#include <iostream>
#include <limits>
#include "./EvolutionSimulator/SimulationManager.h"
#include "./EvolutionSimulator/exceptions.h"

int main() {
    SimulationManager* manager = new SimulationManager();
    bool running = true;
    int lastAction = 0;

    while (running) {
        try {
            int action = manager->run(lastAction);
            if (action == 0) running = false;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }

    delete manager;
    return 0;
}
