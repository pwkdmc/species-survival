#ifndef STATISTICS_H
#define STATISTICS_H

#include <vector>
#include <string>
#include <map>
#include <memory>

class Creature;

class Statistics {
public:
    struct SpeciesStats {
        int currentCount = 0;
        int totalBorn = 0;
        int totalDied = 0;
        double avgSpeed = 0.0;
        double avgStrength = 0.0;
        double avgFertility = 0.0;
        double avgMaxAge = 0.0;
        int minSpeed = 0;
        int maxSpeed = 0;
        int minStrength = 0;
        int maxStrength = 0;
    };

private:
    std::map<std::string, SpeciesStats> stats;
    std::map<std::string, std::vector<int>> populationHistory;

public:
    void update(const std::vector<std::shared_ptr<Creature>>& creatures);
    void recordBirth(const std::string& species);
    void recordDeath(const std::string& species);
    void displayGeneral() const;
    void displaySpecies(const std::string& species) const;
    void displayTopCreatures(const std::vector<std::shared_ptr<Creature>>& creatures, const std::string& by) const;
    void displayPopulationChart() const;
    bool hasSpecies(const std::string& species) const;
    const std::map<std::string, SpeciesStats>& getStats() const;
    void clear();
    std::string toString() const;
    void fromString(const std::string& data);
};

#endif
