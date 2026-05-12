#include "Herbivore.h"
#include "Map.h"
#include "Tile.h"
#include "exceptions.h"
#include <iostream>
#include <algorithm>

Herbivore::Herbivore(const std::string& species, int health, int satiety, int maxAge,
                     int speed, int strength, int fertility)
    : Creature(species, health, satiety, maxAge, speed, strength, fertility, DietType::HERBIVORE) {
    std::cout << "\033[1;31mСоздан Herbivore ID=" << getId() << "\033[0m\n";
}

Herbivore::Herbivore(const Herbivore& other) : Creature(other) {
    std::cout << "\033[1;31mСоздан Herbivore (копия) ID=" << getId() << "\033[0m\n";
}

Herbivore& Herbivore::operator=(const Herbivore& other) {
    if (this != &other) {
        Creature::operator=(other);
    }
    std::cout << "\033[1;31mПрисвоен Herbivore ID=" << getId() << "\033[0m\n";
    return *this;
}

Herbivore::~Herbivore() {
    std::cout << "\033[1;31mУдален Herbivore ID=" << getId() << "\033[0m\n";
}

Creature* Herbivore::clone() const {
    return new Herbivore(*this);
}

void Herbivore::move() {
    if (!isAlive() || !map) return;
    Tile* target = map->findNearestPlant(this);
    if (!target) return;

    int newX = x;
    int newY = y;
    if (target->getX() > x) newX = x + 1;
    else if (target->getX() < x) newX = x - 1;
    else if (target->getY() > y) newY = y + 1;
    else if (target->getY() < y) newY = y - 1;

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

void Herbivore::eat() {
    if (!isAlive() || !map) return;
    Tile* tile = map->getTile(x, y);
    if (!tile || tile->getPlants() <= 0) return;
    int amount = std::min(tile->getPlants(), 20);
    tile->removePlant(amount);
    satiety = std::min(100, satiety + amount);
    heal(amount / 2);
}

void Herbivore::reproduce() {
    if (!isAlive()) return;
}

bool Herbivore::canSurviveIn(TerrainType terrain) const {
    return Creature::canSurviveIn(terrain);
}
