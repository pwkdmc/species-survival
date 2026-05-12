#include "Omnivore.h"
#include "Map.h"
#include "Tile.h"
#include "exceptions.h"
#include <iostream>
#include <algorithm>

Omnivore::Omnivore(const std::string& species, int health, int satiety, int maxAge,
                   int speed, int strength, int fertility)
    : Creature(species, health, satiety, maxAge, speed, strength, fertility, DietType::OMNIVORE) {
    std::cout << "\033[1;31mСоздан Omnivore ID=" << getId() << "\033[0m\n";
}

Omnivore::Omnivore(const Omnivore& other) : Creature(other) {
    std::cout << "\033[1;31mСоздан Omnivore (копия) ID=" << getId() << "\033[0m\n";
}

Omnivore& Omnivore::operator=(const Omnivore& other) {
    if (this != &other) {
        Creature::operator=(other);
    }
    std::cout << "\033[1;31mПрисвоен Omnivore ID=" << getId() << "\033[0m\n";
    return *this;
}

Omnivore::~Omnivore() {
    std::cout << "\033[1;31mУдален Omnivore ID=" << getId() << "\033[0m\n";
}

Creature* Omnivore::clone() const {
    return new Omnivore(*this);
}

void Omnivore::move() {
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

void Omnivore::eat() {
    if (!isAlive() || !map) return;
    Tile* tile = map->getTile(x, y);
    if (!tile) return;
    for (const auto& c : tile->getCreatures()) {
        if (c.get() != this && c->isAlive() && c->getStrength() < strength) {
            c->takeDamage(strength);
            if (!c->isAlive()) {
                satiety = std::min(100, satiety + 30);
                heal(10);
            }
            return;
        }
    }
    if (tile->getPlants() > 0) {
        int amount = std::min(tile->getPlants(), 15);
        tile->removePlant(amount);
        satiety = std::min(100, satiety + amount);
        heal(amount / 3);
    }
}

void Omnivore::reproduce() {
    if (!isAlive()) return;
}

bool Omnivore::canSurviveIn(TerrainType terrain) const {
    return Creature::canSurviveIn(terrain);
}
