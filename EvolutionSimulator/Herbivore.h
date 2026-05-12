#ifndef HERBIVORE_H
#define HERBIVORE_H

#include "Creature.h"

class Herbivore : public Creature {
public:
    Herbivore(const std::string& species, int health, int satiety, int maxAge,
              int speed, int strength, int fertility);
    Herbivore(const Herbivore& other);
    Herbivore& operator=(const Herbivore& other);
    ~Herbivore() override;

    Creature* clone() const override;
    void move() override;
    void eat() override;
    void reproduce() override;
    bool canSurviveIn(TerrainType terrain) const override;
};

#endif
