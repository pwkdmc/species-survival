#ifndef CREATURE_H
#define CREATURE_H

#include <string>
#include <iostream>
#include <algorithm>
#include <memory>

class Map;

#include "TerrainType.h"

enum class DietType { HERBIVORE, PREDATOR, OMNIVORE };
enum class DeathCause { ALIVE, STARVATION, OLD_AGE, ATTACK, ENVIRONMENT };
enum class HabitatType { TERRESTRIAL, HYDROBIONT, AMPHIBIOUS };
enum class TerrainType;

class Creature : public std::enable_shared_from_this<Creature> {
protected:
    int id;
    std::string species;
    int health;
    int satiety;
    int age;
    int maxAge;
    int speed;
    int strength;
    int fertility;
    DietType dietType;
    HabitatType habitat;
    bool alive;
    DeathCause deathCause;
    int x;
    int y;
    Map* map;

    static int nextId;
    static int totalCreated;

public:
    Creature(const std::string& species, int health, int satiety, int maxAge,
             int speed, int strength, int fertility, DietType dietType,
             HabitatType habitat = HabitatType::TERRESTRIAL);
    Creature(const Creature& other);
    Creature& operator=(const Creature& other);
    virtual ~Creature();

    virtual Creature* clone() const = 0;
    virtual void move() = 0;
    virtual void eat() = 0;
    virtual void reproduce() = 0;
    virtual void ageUp();
    virtual std::string getInfo() const;
    virtual bool isAlive() const;

    int getId() const;
    std::string getSpecies() const;
    int getHealth() const;
    int getSatiety() const;
    int getAge() const;
    int getMaxAge() const;
    int getSpeed() const;
    int getStrength() const;
    int getFertility() const;
    DietType getDietType() const;
    HabitatType getHabitat() const;
    void setHabitat(HabitatType h);
    DeathCause getDeathCause() const;
    std::string getDeathCauseString() const;
    int getX() const;
    int getY() const;

    void setHealth(int value);
    void setSatiety(int value);
    void setDeathCause(DeathCause cause);
    void setPosition(int newX, int newY);
    void setMap(Map* m);

    static int getTotalCreated();
    static void resetTotalCreated();

    void takeDamage(int amount);
    void heal(int amount);
    void increaseHunger(int amount);

    virtual bool canSurviveIn(TerrainType terrain) const;
    virtual bool canEatPlants() const;
    virtual bool canAttack() const;
    virtual std::string getTypeName() const;

protected:
    void initFrom(const Creature& other);
};

#endif
