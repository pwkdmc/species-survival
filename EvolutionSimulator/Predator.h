#ifndef PREDATOR_H
#define PREDATOR_H

#include "Creature.h"

class Predator : public Creature {
public:
    Predator(const std::string& species, int health, int satiety, int maxAge,
             int speed, int strength, int fertility);
    Predator(const Predator& other);
    Predator& operator=(const Predator& other);
    ~Predator() override;

    Creature* clone() const override;
    void move() override;
    void eat() override;
    void reproduce() override;
    bool canSurviveIn(TerrainType terrain) const override;
};

#endif
