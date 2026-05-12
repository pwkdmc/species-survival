#include "Tile.h"
#include "Creature.h"
#include <algorithm>

Tile::Tile(int x, int y, TerrainType terrain)
    : x(x), y(y), terrain(terrain), plants(0) {
    std::cout << "\033[1;31mСоздан Tile (" << x << "," << y << ")\033[0m\n";
    switch (terrain) {
        case TerrainType::FOREST:
            plants = 30;
            break;
        case TerrainType::FIELD:
            plants = 15;
            break;
        case TerrainType::DESERT:
            plants = 3;
            break;
        case TerrainType::WATER:
            plants = 0;
            break;
        case TerrainType::MOUNTAIN:
            plants = 0;
            break;
    }
}

Tile::~Tile() {
    std::cout << "\033[1;31mУдален Tile (" << x << "," << y << ")\033[0m\n";
}

TerrainType Tile::getTerrain() const {
    return terrain;
}

int Tile::getPlants() const {
    return plants;
}

int Tile::getX() const {
    return x;
}

int Tile::getY() const {
    return y;
}

std::vector<std::shared_ptr<Creature>>& Tile::getCreatures() {
    return creatures;
}

const std::vector<std::shared_ptr<Creature>>& Tile::getCreatures() const {
    return creatures;
}

void Tile::setTerrain(TerrainType type) {
    terrain = type;
}

void Tile::setPlants(int amount) {
    plants = amount;
    if (plants < 0) {
        plants = 0;
    }
    int maxP = getMaxPlants();
    if (plants > maxP) {
        plants = maxP;
    }
}

void Tile::addPlant(int amount) {
    plants += amount;
    int maxP = getMaxPlants();
    if (plants > maxP) {
        plants = maxP;
    }
}

void Tile::removePlant(int amount) {
    plants -= amount;
    if (plants < 0) {
        plants = 0;
    }
}

void Tile::addCreature(std::shared_ptr<Creature> creature) {
    if (creature) {
        creatures.push_back(creature);
    }
}

void Tile::removeCreature(Creature* creature) {
    auto it = std::find_if(creatures.begin(), creatures.end(),
        [creature](const std::shared_ptr<Creature>& c) { return c.get() == creature; });
    if (it != creatures.end()) {
        creatures.erase(it);
    }
}

std::string Tile::getTerrainName() const {
    switch (terrain) {
        case TerrainType::FOREST: return "Лес";
        case TerrainType::FIELD: return "Поле";
        case TerrainType::DESERT: return "Пустыня";
        case TerrainType::WATER: return "Вода";
        case TerrainType::MOUNTAIN: return "Горы";
    }
    return "Неизвестно";
}

int Tile::getMovementCost() const {
    switch (terrain) {
        case TerrainType::FOREST: return 2;
        case TerrainType::FIELD: return 1;
        case TerrainType::DESERT: return 2;
        case TerrainType::WATER: return 3;
        case TerrainType::MOUNTAIN: return 100;
    }
    return 1;
}

int Tile::getPlantRegenerationRate() const {
    switch (terrain) {
        case TerrainType::FOREST: return 5;
        case TerrainType::FIELD: return 3;
        case TerrainType::DESERT: return 1;
        case TerrainType::WATER: return 2;
        case TerrainType::MOUNTAIN: return 0;
    }
    return 0;
}

int Tile::getMaxPlants() const {
    switch (terrain) {
        case TerrainType::FOREST: return 50;
        case TerrainType::FIELD: return 30;
        case TerrainType::DESERT: return 10;
        case TerrainType::WATER: return 20;
        case TerrainType::MOUNTAIN: return 0;
    }
    return 0;
}

std::string Tile::getDisplayChar() const {
    if (!creatures.empty()) {
        const Creature* c = creatures[0].get();
        if (c->getDietType() == DietType::HERBIVORE) return "H";
        if (c->getDietType() == DietType::PREDATOR) return "P";
        if (c->getDietType() == DietType::OMNIVORE) return "O";
    }
    switch (terrain) {
        case TerrainType::FOREST: return "T";
        case TerrainType::FIELD: return ".";
        case TerrainType::DESERT: return "~";
        case TerrainType::WATER: return "W";
        case TerrainType::MOUNTAIN: return "^";
    }
    return "?";
}

int Tile::getHideChance() const {
    switch (terrain) {
        case TerrainType::FOREST: return 70;
        case TerrainType::FIELD: return 20;
        case TerrainType::DESERT: return 10;
        case TerrainType::WATER: return 0;
        case TerrainType::MOUNTAIN: return 0;
    }
    return 0;
}
