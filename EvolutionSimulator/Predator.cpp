#include "Predator.h"
#include "Map.h"
#include "Tile.h"
#include "exceptions.h"
#include <iostream>
#include <algorithm>

Predator::Predator(const std::string& species, int health, int satiety, int maxAge,
                   int speed, int strength, int fertility)
    : Creature(species, health, satiety, maxAge, speed, strength, fertility, DietType::PREDATOR) {
    std::cout << "\033[1;31mСоздан Predator ID=" << getId() << "\033[0m\n";
}

Predator::Predator(const Predator& other) : Creature(other) {
    std::cout << "\033[1;31mСоздан Predator (копия) ID=" << getId() << "\033[0m\n";
}

Predator& Predator::operator=(const Predator& other) {
    if (this != &other) {
        Creature::operator=(other);
    }
    std::cout << "\033[1;31mПрисвоен Predator ID=" << getId() << "\033[0m\n";
    return *this;
}

Predator::~Predator() {
    std::cout << "\033[1;31mУдален Predator ID=" << getId() << "\033[0m\n";
}

Creature* Predator::clone() const {
    return new Predator(*this);
}

void Predator::move() {
    if (!isAlive() || !map) return;
    Creature* prey = map->findNearestPrey(this);
    if (!prey || !prey->isAlive()) return;

    int newX = x;
    int newY = y;
    if (prey->getX() > x) newX = x + 1;
    else if (prey->getX() < x) newX = x - 1;
    else if (prey->getY() > y) newY = y + 1;
    else if (prey->getY() < y) newY = y - 1;

    if (map->isValidPosition(newX, newY)) {
        Tile* newTile = map->getTile(newX, newY);
        if (!newTile->getCreatures().empty() || !canSurviveIn(newTile->getTerrain())) {
            return;
        }
        Tile* current = map->getTile(x, y);
        if (current) current->removeCreature(this);
        x = newX;
        y = newY;
        newTile->addCreature(shared_from_this());
    }
}

void Predator::eat() {
    if (!isAlive() || !map) return;
    Tile* tile = map->getTile(x, y);
    if (!tile) return;
    for (const auto& c : tile->getCreatures()) {
        if (c.get() != this && c->isAlive() &&
            (c->getDietType() == DietType::HERBIVORE || c->getDietType() == DietType::OMNIVORE)) {
            if (strength >= c->getStrength()) {
                c->takeDamage(strength * 2);
                if (!c->isAlive()) {
                    satiety = std::min(100, satiety + 40);
                    heal(10);
                }
                return;
            } else {
                takeDamage(c->getStrength() / 2);
                return;
            }
        }
    }
}

void Predator::reproduce() {
    if (!isAlive()) return;
}

bool Predator::canSurviveIn(TerrainType terrain) const {
    return Creature::canSurviveIn(terrain);
}
