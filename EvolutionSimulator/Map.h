#ifndef MAP_H
#define MAP_H

#include <vector>
#include <random>
#include "Tile.h"

class Creature;

class Map {
private:
    int width;
    int height;
    std::vector<std::vector<Tile*>> grid;
    mutable std::mt19937 rng;

public:
    Map(int width, int height);
    ~Map();

    int getWidth() const;
    int getHeight() const;
    Tile* getTile(int x, int y) const;

    void regeneratePlants(int modifier = 0);
    void changePlants(int delta);
    void addCreature(std::shared_ptr<Creature> creature, int x, int y);
    void removeCreature(Creature* creature);
    Creature* findNearestPrey(Creature* predator) const;
    Tile* findNearestPlant(Creature* herbivore) const;
    void display() const;
    bool isValidPosition(int x, int y) const;
    void randomizeTerrain();
    void initializePlants();
};

#endif
