#ifndef SIMULATION_MANAGER_H
#define SIMULATION_MANAGER_H

#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <thread>
#include <memory>
#include "Map.h"
#include "Statistics.h"
#include "Creature.h"

class SimulationManager {
private:
    Map* map;
    std::vector<std::shared_ptr<Creature>> creatures;
    Statistics stats;
    int day;
    bool autoMode;
    int speedDelay;
    int plantRegenModifier;
    std::string saveFile;
    std::mt19937 rng;

    int getValidatedInt(const std::string& prompt, int min, int max);
    std::string getValidatedString(const std::string& prompt);
    void displayMainMenu();
    void displaySimulationMenu();
    void displayInterventionMenu();

    void createNewSimulation();
    bool nextDay();
    bool nextMonth();
    void toggleAutoMode();
    void showStatistics();
    void showMap();
    void showSpeciesInfo();
    void showTopCreatures();
    void showPopulationChart();
    void showAllCreatures();
    void intervention();
    void saveSimulation();
    void loadSimulation();
    void exportStatsToCsv();
    void addCreatureMenu();
    void removeCreatureMenu();
    void changeTerrainMenu();
    void modifyPlantsMenu();
    void triggerEventMenu();

    void processCreatureActions();
    void checkEnvironmentDeaths(int x, int y, TerrainType newTerrain);
    void checkDesertDamage(const std::shared_ptr<Creature>& c);
    void clearCreatures();
    std::shared_ptr<Creature> findCreatureById(int id) const;
    std::shared_ptr<Creature> findPartner(const std::shared_ptr<Creature>& c) const;
    Tile* findTargetForMove(const std::shared_ptr<Creature>& c) const;
    Tile* findTargetForMoveReproduction(const std::shared_ptr<Creature>& c) const;
    bool tryRandomMove(const std::shared_ptr<Creature>& c, Tile* currentTile, const std::string& reason);
    void doAttack(const std::shared_ptr<Creature>& attacker,
                  const std::shared_ptr<Creature>& prey,
                  Tile* tile);
    void doReproduction(const std::shared_ptr<Creature>& c1,
                        const std::shared_ptr<Creature>& c2,
                        Tile* tile);
    void doMove(const std::shared_ptr<Creature>& c,
                Tile* currentTile,
                Tile* target,
                const std::string& reason);
    int mutateValue(int base);
    std::shared_ptr<Creature> createCreatureFromType(const std::string& type, const std::string& species,
                                                   int health, int satiety, int maxAge, int speed,
                                                   int strength, int fertility,
                                                   HabitatType habitat = HabitatType::TERRESTRIAL);
    void resetSimulation();
    void handleAutoModeKeys();

public:
    SimulationManager();
    ~SimulationManager();
    int run(int lastAction = 0);
};

#endif
