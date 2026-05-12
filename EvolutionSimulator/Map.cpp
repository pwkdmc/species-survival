#include "Map.h"
#include "Creature.h"
#include "exceptions.h"
#include <iostream>
#include <algorithm>
#include <limits>
#include <cmath>
#include <iomanip>
#include <map>

Map::Map(int width, int height) : width(width), height(height), rng(std::random_device{}()) {
    std::cout << "\033[1;31mСоздан Map " << width << "x" << height << "\033[0m\n";
    grid.resize(height);
    for (int y = 0; y < height; ++y) {
        grid[y].resize(width);
        for (int x = 0; x < width; ++x) {
            grid[y][x] = new Tile(x, y, TerrainType::FIELD);
        }
    }
    randomizeTerrain();
    initializePlants();
}

Map::~Map() {
    std::cout << "\033[1;31mУдален Map\033[0m\n";
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            delete grid[y][x];
        }
    }
}

int Map::getWidth() const {
    return width;
}

int Map::getHeight() const {
    return height;
}

Tile* Map::getTile(int x, int y) const {
    if (!isValidPosition(x, y)) {
        throw MapBoundaryException("Попытка выйти за пределы карты");
    }
    return grid[y][x];
}

void Map::regeneratePlants(int modifier) {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Tile* tile = grid[y][x];
            int rate = tile->getPlantRegenerationRate() + modifier;
            if (rate > 0) {
                int before = tile->getPlants();
                tile->addPlant(rate);
                int after = tile->getPlants();
                if (after != before) {
                    std::cout << "Клетка (" << x << "," << y << "): растения " << after
                              << " (+" << (after - before) << ")\n";
                }
            }
        }
    }
}

void Map::changePlants(int delta) {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Tile* tile = grid[y][x];
            if (delta > 0) {
                tile->addPlant(delta);
            } else if (delta < 0) {
                tile->removePlant(-delta);
            }
        }
    }
}

void Map::addCreature(std::shared_ptr<Creature> creature, int x, int y) {
    if (!isValidPosition(x, y)) {
        throw MapBoundaryException("Неверные координаты для добавления существа");
    }
    Tile* tile = grid[y][x];
    if (tile->getTerrain() == TerrainType::MOUNTAIN) {
        throw InvalidActionException("Невозможно разместить существо в горах");
    }
    tile->addCreature(creature);
    creature->setPosition(x, y);
    creature->setMap(this);
}

void Map::removeCreature(Creature* creature) {
    if (!creature) {
        return;
    }
    int cx = creature->getX();
    int cy = creature->getY();
    if (isValidPosition(cx, cy)) {
        grid[cy][cx]->removeCreature(creature);
    }
}

Creature* Map::findNearestPrey(Creature* predator) const {
    if (!predator) {
        return nullptr;
    }
    int px = predator->getX();
    int py = predator->getY();
    Creature* nearest = nullptr;
    double bestDist = std::numeric_limits<double>::max();

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            for (const auto& c : grid[y][x]->getCreatures()) {
                if (c.get() != predator && c->isAlive() &&
                    (c->getDietType() == DietType::HERBIVORE || c->getDietType() == DietType::OMNIVORE)) {
                    double dist = std::sqrt((x - px) * (x - px) + (y - py) * (y - py));
                    if (dist < bestDist) {
                        bestDist = dist;
                        nearest = c.get();
                    }
                }
            }
        }
    }
    return nearest;
}

Tile* Map::findNearestPlant(Creature* herbivore) const {
    if (!herbivore) {
        return nullptr;
    }
    int hx = herbivore->getX();
    int hy = herbivore->getY();
    Tile* nearest = nullptr;
    double bestDist = std::numeric_limits<double>::max();

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Tile* tile = grid[y][x];
            if (tile->getPlants() > 0) {
                double dist = std::sqrt((x - hx) * (x - hx) + (y - hy) * (y - hy));
                if (dist < bestDist) {
                    bestDist = dist;
                    nearest = tile;
                }
            }
        }
    }
    return nearest;
}

void Map::display() const {
    std::cout << "   ";
    for (int y = 0; y < height; ++y) {
        std::cout << std::setw(3) << y;
    }
    std::cout << "\n   +";
    for (int y = 0; y < height; ++y) {
        std::cout << "---";
    }
    std::cout << "+\n";
    for (int x = 0; x < width; ++x) {
        std::cout << std::setw(2) << x << " |";
        for (int y = 0; y < height; ++y) {
            std::cout << " " << grid[y][x]->getDisplayChar() << " ";
        }
        std::cout << "|\n";
    }
    std::cout << "   +";
    for (int y = 0; y < height; ++y) {
        std::cout << "---";
    }
    std::cout << "+\n";

    std::cout << "= Характеристики клеток =\n";
    for (int x = 0; x < width; ++x) {
        for (int y = 0; y < height; ++y) {
            Tile* t = grid[y][x];
            std::cout << "(" << x << "," << y << "): " << t->getTerrainName()
                      << ", растения: " << t->getPlants();
            std::map<std::string, int> counts;
            for (const auto& c : t->getCreatures()) {
                if (c && c->isAlive()) {
                    counts[c->getSpecies()]++;
                }
            }
            if (!counts.empty()) {
                std::cout << ", животные:";
                for (const auto& pair : counts) {
                    std::cout << " " << pair.first << "=" << pair.second;
                }
            } else {
                std::cout << ", животных нет";
            }
            std::cout << "\n";
        }
    }
    std::cout << "H-травоядное P-хищник O-всеядное T-лес .-поле ~-пустыня W-вода ^-горы\n";
}

bool Map::isValidPosition(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

void Map::randomizeTerrain() {
    std::uniform_int_distribution<int> dist(0, 4);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            delete grid[y][x];
            TerrainType t;
            int r = dist(rng);
            switch (r) {
                case 0: t = TerrainType::FOREST; break;
                case 1: t = TerrainType::FIELD; break;
                case 2: t = TerrainType::DESERT; break;
                case 3: t = TerrainType::WATER; break;
                case 4: t = TerrainType::MOUNTAIN; break;
                default: t = TerrainType::FIELD; break;
            }
            grid[y][x] = new Tile(x, y, t);
        }
    }
}

void Map::initializePlants() {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            grid[y][x]->setPlants(grid[y][x]->getMaxPlants() / 2);
        }
    }
}
