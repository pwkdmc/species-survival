#ifndef TILE_H
#define TILE_H

#include <vector>
#include <string>
#include <memory>
#include "TerrainType.h"

class Creature;

class Tile {
private:
    int x;
    int y;
    TerrainType terrain;
    int plants;
    std::vector<std::shared_ptr<Creature>> creatures;

public:
    Tile(int x, int y, TerrainType terrain);
    ~Tile();

    TerrainType getTerrain() const;
    int getPlants() const;
    int getX() const;
    int getY() const;

    std::vector<std::shared_ptr<Creature>>& getCreatures();
    const std::vector<std::shared_ptr<Creature>>& getCreatures() const;

    void setTerrain(TerrainType type);
    void setPlants(int amount);
    void addPlant(int amount);
    void removePlant(int amount);
    void addCreature(std::shared_ptr<Creature> creature);
    void removeCreature(Creature* creature);

    std::string getTerrainName() const;
    int getMovementCost() const;
    int getPlantRegenerationRate() const;
    int getMaxPlants() const;
    std::string getDisplayChar() const;
    int getHideChance() const;
};

#endif
