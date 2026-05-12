#ifndef OMNIVORE_H
#define OMNIVORE_H

#include "Creature.h"

class Omnivore : public Creature {
public:
    Omnivore(const std::string& species, int health, int satiety, int maxAge,
             int speed, int strength, int fertility);
    Omnivore(const Omnivore& other);
    Omnivore& operator=(const Omnivore& other);
    ~Omnivore() override;

    Creature* clone() const override;
    void move() override;
    void eat() override;
    void reproduce() override;
    bool canSurviveIn(TerrainType terrain) const override;
};

#endif
