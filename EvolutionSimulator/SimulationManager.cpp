#include "SimulationManager.h"
#include "Creature.h"
#include "Herbivore.h"
#include "Predator.h"
#include "Omnivore.h"
#include "Tile.h"
#include "Map.h"
#include "exceptions.h"
#include <iostream>
#include <limits>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>
#include <chrono>
#include <thread>
#include <conio.h>
#include <functional>

SimulationManager::SimulationManager()
    : map(nullptr), day(0), autoMode(false), speedDelay(1000), plantRegenModifier(0),
      saveFile("simulation_save.txt"), rng(std::random_device{}()) {
    std::cout << "\033[1;31mСоздан SimulationManager\033[0m\n";
}

SimulationManager::~SimulationManager() {
    resetSimulation();
    std::cout << "\033[1;31mУдален SimulationManager\033[0m\n";
}

void SimulationManager::resetSimulation() {
    clearCreatures();
    if (map) {
        delete map;
        map = nullptr;
    }
    stats.clear();
    Creature::resetTotalCreated();
    day = 0;
    autoMode = false;
    speedDelay = 1000;
    plantRegenModifier = 0;
}

int SimulationManager::getValidatedInt(const std::string& prompt, int min, int max) {
    int value;
    std::cout << prompt;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw InputException("Неверный ввод: нужно число");
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (value < min || value > max) {
        throw InputException("Значение должно быть от " + std::to_string(min) + " до " + std::to_string(max));
    }
    return value;
}

std::string SimulationManager::getValidatedString(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin >> std::ws, value);
    if (value.empty()) {
        throw InputException("Поле не может быть пустым");
    }
    return value;
}

void SimulationManager::displayMainMenu() {
    std::cout << "=== ЭВОЛЮЦИОННЫЙ СИМУЛЯТОР ===\n";
    std::cout << "1. Начать новую симуляцию\n";
    std::cout << "2. Загрузить сохранение\n";
    std::cout << "0. Выход\n";
}

void SimulationManager::displaySimulationMenu() {
    std::cout << "=== УПРАВЛЕНИЕ ===\n";
    std::cout << "1. Следующий день\n";
    std::cout << "2. Следующий месяц (30 дней)\n";
    std::cout << "3. Автоматический режим (вкл/выкл)\n";
    std::cout << "4. Показать статистику\n";
    std::cout << "5. Показать карту\n";
    std::cout << "6. Информация о виде\n";
    std::cout << "7. Вмешательство\n";
    std::cout << "8. Сохранить\n";
    std::cout << "9. Топ существ\n";
    std::cout << "10. График популяций\n";
    std::cout << "11. Показать всех животных\n";
    std::cout << "12. Экспорт статистики в CSV\n";
    std::cout << "0. Выход\n";
}

void SimulationManager::displayInterventionMenu() {
    std::cout << "== ВМЕШАТЕЛЬСТВО ==\n";
    std::cout << "1. Добавить существо\n";
    std::cout << "2. Удалить существо по ID\n";
    std::cout << "3. Изменить тип местности\n";
    std::cout << "4. Изменить растения на клетке\n";
    std::cout << "5. Вызвать случайное событие\n";
    std::cout << "0. Назад\n";
}

void SimulationManager::createNewSimulation() {
    resetSimulation();

    int size = 0;
    while (true) {
        try {
            std::cout << "Введите размер карты (5-20):\n";
            size = getValidatedInt("", 5, 20);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    map = new Map(size, size);

    auto getSuitableTiles = [this](const std::shared_ptr<Creature>& c) -> std::vector<std::pair<int, int>> {
        std::vector<std::pair<int, int>> tiles;
        for (int y = 0; y < map->getHeight(); ++y) {
            for (int x = 0; x < map->getWidth(); ++x) {
                if (c->canSurviveIn(map->getTile(x, y)->getTerrain())) {
                    tiles.push_back({x, y});
                }
            }
        }
        return tiles;
    };

    auto placeCreature = [this](const std::shared_ptr<Creature>& c,
                                const std::vector<std::pair<int, int>>& tiles) -> bool {
        if (tiles.empty()) return false;
        std::uniform_int_distribution<int> dist(0, (int)tiles.size() - 1);
        int idx = dist(rng);
        int x = tiles[idx].first;
        int y = tiles[idx].second;
        try {
            map->addCreature(c, x, y);
            creatures.push_back(c);
            return true;
        } catch (const EvolutionException& e) {
            return false;
        }
    };

    int placed = 0;
    for (int i = 0; i < 2; ++i) {
        auto c = std::make_shared<Herbivore>("Заяц", 80, 60, 30, 3, 2, 70);
        c->setHabitat(HabitatType::TERRESTRIAL);
        if (placeCreature(c, getSuitableTiles(c))) {
            stats.recordBirth("Заяц");
            placed++;
        }
    }
    for (int i = 0; i < 2; ++i) {
        auto c = std::make_shared<Predator>("Волк", 90, 70, 50, 4, 8, 30);
        c->setHabitat(HabitatType::TERRESTRIAL);
        if (placeCreature(c, getSuitableTiles(c))) {
            stats.recordBirth("Волк");
            placed++;
        }
    }
    for (int i = 0; i < 2; ++i) {
        auto c = std::make_shared<Omnivore>("Медведь", 100, 80, 40, 2, 6, 40);
        c->setHabitat(HabitatType::TERRESTRIAL);
        if (placeCreature(c, getSuitableTiles(c))) {
            stats.recordBirth("Медведь");
            placed++;
        }
    }
    for (int i = 0; i < 2; ++i) {
        auto c = std::make_shared<Herbivore>("Рыба", 60, 70, 25, 4, 1, 60);
        c->setHabitat(HabitatType::HYDROBIONT);
        if (placeCreature(c, getSuitableTiles(c))) {
            stats.recordBirth("Рыба");
            placed++;
        }
    }
    for (int i = 0; i < 2; ++i) {
        auto c = std::make_shared<Omnivore>("Лягушка", 50, 60, 20, 3, 3, 55);
        c->setHabitat(HabitatType::AMPHIBIOUS);
        if (placeCreature(c, getSuitableTiles(c))) {
            stats.recordBirth("Лягушка");
            placed++;
        }
    }

    stats.update(creatures);
    std::cout << "Симуляция создана (карта " << size << "x" << size << "), размещено существ: " << placed << "\n";
}

bool SimulationManager::nextDay() {
    if (!map) {
        throw InvalidActionException("Симуляция не создана");
    }
    day++;
    std::cout << "= День " << day << " =\n";

    std::uniform_int_distribution<int> weatherDist(0, 99);
    int weatherRoll = weatherDist(rng);
    if (weatherRoll < 10) {
        std::uniform_int_distribution<int> eventType(0, 1);
        if (eventType(rng) == 0) {
            std::cout << "Засуха. Количество растений уменьшилось на 1\n";
            map->changePlants(-1);
        } else {
            std::cout << "Дождь. Количество растений увеличилось на 1\n";
            map->changePlants(1);
        }
    }

    map->regeneratePlants();
    processCreatureActions();

    for (auto it = creatures.begin(); it != creatures.end(); ) {
        auto c = *it;
        if (!c || !c->isAlive()) {
            if (c) {
                map->removeCreature(c.get());
                stats.recordDeath(c->getSpecies());
            }
            it = creatures.erase(it);
        } else {
            ++it;
        }
    }

    stats.update(creatures);

    int aliveCount = 0;
    for (const auto& c : creatures) {
        if (c && c->isAlive()) aliveCount++;
    }

    std::cout << "Итог дня: живых существ: " << aliveCount << "\n";

    if (aliveCount == 0) {
        std::cout << "Все существа вымерли. Симуляция завершена\n";
        return false;
    }
    return true;
}

bool SimulationManager::nextMonth() {
    for (int i = 0; i < 30; ++i) {
        if (!nextDay()) {
            resetSimulation();
            return false;
        }
    }
    return true;
}

void SimulationManager::toggleAutoMode() {
    autoMode = !autoMode;
    std::cout << "Автоматический режим: " << (autoMode ? "вкл" : "выкл") << "\n";
    if (autoMode) {
        std::cout << "Управление: стрелки вверх/вниз — скорость, q — выход\n";
    }
}

void SimulationManager::showAllCreatures() {
    if (!map) {
        throw InvalidActionException("Симуляция не создана");
    }
    std::cout << "= Все животные =\n";
    bool found = false;
    for (const auto& c : creatures) {
        if (c && c->isAlive()) {
            found = true;
            std::cout << c->getInfo() << " Клетка: (" << c->getX() << "," << c->getY() << ")\n";
        }
    }
    if (!found) {
        std::cout << "Нет живых животных\n";
    }
}

void SimulationManager::showStatistics() {
    if (!map) {
        throw InvalidActionException("Симуляция не создана");
    }
    stats.displayGeneral();
}

void SimulationManager::showMap() {
    if (!map) {
        throw InvalidActionException("Симуляция не создана");
    }
    map->display();
}

void SimulationManager::showSpeciesInfo() {
    if (!map) {
        throw InvalidActionException("Симуляция не создана");
    }
    auto st = stats.getStats();
    if (st.empty()) {
        std::cout << "Нет видов\n";
        return;
    }
    std::cout << "Доступные виды:\n";
    int idx = 1;
    for (const auto& pair : st) {
        std::cout << idx++ << ". " << pair.first << "\n";
    }
    int choice = 0;
    while (true) {
        try {
            std::cout << "Выберите вид:\n";
            choice = getValidatedInt("", 1, (int)st.size());
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    idx = 1;
    for (const auto& pair : st) {
        if (idx == choice) {
            stats.displaySpecies(pair.first);
            return;
        }
        idx++;
    }
}

void SimulationManager::showTopCreatures() {
    if (!map) {
        throw InvalidActionException("Симуляция не создана");
    }
    std::cout << "1. По скорости\n";
    std::cout << "2. По силе\n";
    std::cout << "3. По здоровью\n";
    std::cout << "4. По возрасту\n";
    int choice = 0;
    while (true) {
        try {
            std::cout << "Выберите критерий:\n";
            choice = getValidatedInt("", 1, 4);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    std::string by;
    switch (choice) {
        case 1: by = "speed"; break;
        case 2: by = "strength"; break;
        case 3: by = "health"; break;
        case 4: by = "age"; break;
    }
    stats.displayTopCreatures(creatures, by);
}

void SimulationManager::showPopulationChart() {
    if (!map) {
        throw InvalidActionException("Симуляция не создана");
    }
    stats.displayPopulationChart();
}

void SimulationManager::intervention() {
    if (!map) {
        throw InvalidActionException("Симуляция не создана");
    }
    bool inMenu = true;
    while (inMenu) {
        try {
            displayInterventionMenu();
            std::cout << "Выберите действие:\n";
            int choice = getValidatedInt("", 0, 5);
            switch (choice) {
                case 1: addCreatureMenu(); break;
                case 2: removeCreatureMenu(); break;
                case 3: changeTerrainMenu(); break;
                case 4: modifyPlantsMenu(); break;
                case 5: triggerEventMenu(); break;
                case 0: inMenu = false; break;
            }
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
}

void SimulationManager::addCreatureMenu() {
    std::cout << "1. Травоядное\n";
    std::cout << "2. Хищник\n";
    std::cout << "3. Всеядное\n";
    int type = 0;
    while (true) {
        try {
            std::cout << "Выберите тип:\n";
            type = getValidatedInt("", 1, 3);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    std::string species;
    while (true) {
        try {
            species = getValidatedString("Введите название вида:\n");
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    int health = 0;
    while (true) {
        try {
            std::cout << "Введите здоровье (1-100):\n";
            health = getValidatedInt("", 1, 100);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    int satiety = 0;
    while (true) {
        try {
            std::cout << "Введите сытость (1-100):\n";
            satiety = getValidatedInt("", 1, 100);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    int maxAge = 0;
    while (true) {
        try {
            std::cout << "Введите максимальный возраст (1-100):\n";
            maxAge = getValidatedInt("", 1, 100);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    int speed = 0;
    while (true) {
        try {
            std::cout << "Введите скорость (1-10):\n";
            speed = getValidatedInt("", 1, 10);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    int strength = 0;
    while (true) {
        try {
            std::cout << "Введите силу (1-100):\n";
            strength = getValidatedInt("", 1, 100);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    int fertility = 0;
    while (true) {
        try {
            std::cout << "Введите плодовитость (1-100):\n";
            fertility = getValidatedInt("", 1, 100);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    std::cout << "1. Сухопутное (не вода, не горы)\n";
    std::cout << "2. Гидробионт (только вода)\n";
    std::cout << "3. Земноводное (не горы)\n";
    int habitatChoice = 0;
    while (true) {
        try {
            std::cout << "Выберите среду обитания:\n";
            habitatChoice = getValidatedInt("", 1, 3);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    HabitatType habitat;
    switch (habitatChoice) {
        case 1: habitat = HabitatType::TERRESTRIAL; break;
        case 2: habitat = HabitatType::HYDROBIONT; break;
        case 3: habitat = HabitatType::AMPHIBIOUS; break;
        default: habitat = HabitatType::TERRESTRIAL; break;
    }
    int x = 0;
    while (true) {
        try {
            std::cout << "Введите координату X (0-" << (map->getWidth() - 1) << "):\n";
            x = getValidatedInt("", 0, map->getWidth() - 1);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    int y = 0;
    while (true) {
        try {
            std::cout << "Введите координату Y (0-" << (map->getHeight() - 1) << "):\n";
            y = getValidatedInt("", 0, map->getHeight() - 1);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }

    auto c = createCreatureFromType(type == 1 ? "HERBIVORE" : type == 2 ? "PREDATOR" : "OMNIVORE",
                                    species, health, satiety, maxAge, speed, strength, fertility, habitat);

    Tile* targetTile = map->getTile(x, y);
    if (!c->canSurviveIn(targetTile->getTerrain())) {
        std::string habitatStr;
        switch (habitat) {
            case HabitatType::TERRESTRIAL: habitatStr = "сухопутное"; break;
            case HabitatType::HYDROBIONT: habitatStr = "гидробионт"; break;
            case HabitatType::AMPHIBIOUS: habitatStr = "земноводное"; break;
        }
        throw InvalidActionException(habitatStr + " существо не может жить в "
                                     + targetTile->getTerrainName());
    }

    try {
        map->addCreature(c, x, y);
        creatures.push_back(c);
        stats.recordBirth(species);
        std::cout << "Существо добавлено (ID=" << c->getId() << ")\n";
    } catch (const EvolutionException& e) {
        throw;
    }
}

void SimulationManager::removeCreatureMenu() {
    int id = 0;
    while (true) {
        try {
            std::cout << "Введите ID существа:\n";
            id = getValidatedInt("", 1, 1000000);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    auto c = findCreatureById(id);
    if (!c) {
        throw CreatureNotFoundException("Существо с ID=" + std::to_string(id) + " не найдено");
    }
    map->removeCreature(c.get());
    auto it = std::find(creatures.begin(), creatures.end(), c);
    if (it != creatures.end()) {
        creatures.erase(it);
    }
    stats.recordDeath(c->getSpecies());
    std::cout << "Существо удалено\n";
}

void SimulationManager::changeTerrainMenu() {
    int x = 0;
    while (true) {
        try {
            std::cout << "Введите X (0-" << (map->getWidth() - 1) << "):\n";
            x = getValidatedInt("", 0, map->getWidth() - 1);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    int y = 0;
    while (true) {
        try {
            std::cout << "Введите Y (0-" << (map->getHeight() - 1) << "):\n";
            y = getValidatedInt("", 0, map->getHeight() - 1);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    std::cout << "1. Лес\n";
    std::cout << "2. Поле\n";
    std::cout << "3. Пустыня\n";
    std::cout << "4. Вода\n";
    std::cout << "5. Горы\n";
    int t = 0;
    while (true) {
        try {
            std::cout << "Выберите тип местности:\n";
            t = getValidatedInt("", 1, 5);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    TerrainType tt;
    switch (t) {
        case 1: tt = TerrainType::FOREST; break;
        case 2: tt = TerrainType::FIELD; break;
        case 3: tt = TerrainType::DESERT; break;
        case 4: tt = TerrainType::WATER; break;
        case 5: tt = TerrainType::MOUNTAIN; break;
        default: tt = TerrainType::FIELD; break;
    }
    Tile* tile = map->getTile(x, y);
    tile->setTerrain(tt);
    tile->setPlants(tile->getMaxPlants() / 2);
    checkEnvironmentDeaths(x, y, tt);
    std::cout << "Тип местности изменен\n";
}

void SimulationManager::modifyPlantsMenu() {
    int x = 0;
    while (true) {
        try {
            std::cout << "Введите X (0-" << (map->getWidth() - 1) << "):\n";
            x = getValidatedInt("", 0, map->getWidth() - 1);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    int y = 0;
    while (true) {
        try {
            std::cout << "Введите Y (0-" << (map->getHeight() - 1) << "):\n";
            y = getValidatedInt("", 0, map->getHeight() - 1);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    int maxP = map->getTile(x, y)->getMaxPlants();
    int amount = 0;
    while (true) {
        try {
            std::cout << "Введите количество растений (0-" << maxP << "):\n";
            amount = getValidatedInt("", 0, maxP);
            break;
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    map->getTile(x, y)->setPlants(amount);
    std::cout << "Растения изменены\n";
}

void SimulationManager::triggerEventMenu() {
    std::uniform_int_distribution<int> eventDist(0, 3);
    int event = eventDist(rng);
    std::uniform_int_distribution<int> posDist(0, map->getWidth() - 1);

    switch (event) {
        case 0: {
            std::cout << "Засуха. Количество растений уменьшилось на 1\n";
            map->changePlants(-1);
            break;
        }
        case 1: {
            std::cout << "Дождь. Количество растений увеличилось на 1\n";
            map->changePlants(1);
            break;
        }
        case 2: {
            for (int attempts = 0; attempts < 100; ++attempts) {
                int x = posDist(rng);
                int y = posDist(rng);
                Tile* t = map->getTile(x, y);
                if (t->getTerrain() == TerrainType::FOREST || t->getTerrain() == TerrainType::FIELD) {
                    t->setPlants(0);
                    t->setTerrain(TerrainType::DESERT);
                    checkEnvironmentDeaths(x, y, TerrainType::DESERT);
                    std::cout << "Пожар. Клетка (" << x << "," << y << ") становится пустыней\n";
                    break;
                }
            }
            break;
        }
        case 3: {
            for (int attempts = 0; attempts < 100; ++attempts) {
                int x = posDist(rng);
                int y = posDist(rng);
                Tile* t = map->getTile(x, y);
                if (t->getTerrain() == TerrainType::FIELD) {
                    t->setTerrain(TerrainType::WATER);
                    checkEnvironmentDeaths(x, y, TerrainType::WATER);
                    std::cout << "Наводнение. Клетка (" << x << "," << y << ") становится водой\n";
                    break;
                }
            }
            break;
        }
    }
}

void SimulationManager::saveSimulation() {
    std::ofstream file(saveFile);
    if (!file.is_open()) {
        throw FileException("Не удалось открыть файл для сохранения");
    }

    file << "DAY:" << day << "\n";
    file << "MAP:" << map->getWidth() << ":" << map->getHeight() << "\n";
    for (int y = 0; y < map->getHeight(); ++y) {
        for (int x = 0; x < map->getWidth(); ++x) {
            Tile* t = map->getTile(x, y);
            std::string tt;
            switch (t->getTerrain()) {
                case TerrainType::FOREST: tt = "FOREST"; break;
                case TerrainType::FIELD: tt = "FIELD"; break;
                case TerrainType::DESERT: tt = "DESERT"; break;
                case TerrainType::WATER: tt = "WATER"; break;
                case TerrainType::MOUNTAIN: tt = "MOUNTAIN"; break;
            }
            file << "TILE:" << x << ":" << y << ":" << tt << ":" << t->getPlants() << "\n";
        }
    }
    file << "CREATURE_COUNT:" << creatures.size() << "\n";
    for (const auto& c : creatures) {
        if (!c) continue;
        std::string type;
        if (c->getDietType() == DietType::HERBIVORE) type = "HERBIVORE";
        else if (c->getDietType() == DietType::PREDATOR) type = "PREDATOR";
        else type = "OMNIVORE";
        std::string hab;
        switch (c->getHabitat()) {
            case HabitatType::TERRESTRIAL: hab = "TERRESTRIAL"; break;
            case HabitatType::HYDROBIONT: hab = "HYDROBIONT"; break;
            case HabitatType::AMPHIBIOUS: hab = "AMPHIBIOUS"; break;
        }
        file << "CREATURE:" << type << ":" << c->getId() << ":" << c->getSpecies() << ":"
             << c->getHealth() << ":" << c->getSatiety() << ":" << c->getAge() << ":"
             << c->getMaxAge() << ":" << c->getSpeed() << ":" << c->getStrength() << ":"
             << c->getFertility() << ":" << c->getX() << ":" << c->getY() << ":" << hab << "\n";
    }
    file << "STATS_START\n";
    file << stats.toString();
    file << "STATS_END\n";
    file.close();
    std::cout << "Симуляция сохранена\n";
}

void SimulationManager::loadSimulation() {
    std::ifstream file(saveFile);
    if (!file.is_open()) {
        throw FileException("Не удалось открыть файл сохранения");
    }

    resetSimulation();

    std::string line;
    int w = 0, h = 0;
    while (std::getline(file, line)) {
        if (line.find("DAY:") == 0) {
            day = std::stoi(line.substr(4));
        } else if (line.find("MAP:") == 0) {
            std::istringstream ss(line.substr(4));
            std::string token;
            std::getline(ss, token, ':');
            w = std::stoi(token);
            std::getline(ss, token, ':');
            h = std::stoi(token);
            map = new Map(w, h);
        } else if (line.find("TILE:") == 0 && map) {
            std::istringstream ss(line.substr(5));
            std::string token;
            std::getline(ss, token, ':');
            int tx = std::stoi(token);
            std::getline(ss, token, ':');
            int ty = std::stoi(token);
            std::getline(ss, token, ':');
            std::string tt = token;
            std::getline(ss, token, ':');
            int plants = std::stoi(token);
            TerrainType terrain;
            if (tt == "FOREST") terrain = TerrainType::FOREST;
            else if (tt == "FIELD") terrain = TerrainType::FIELD;
            else if (tt == "DESERT") terrain = TerrainType::DESERT;
            else if (tt == "WATER") terrain = TerrainType::WATER;
            else if (tt == "MOUNTAIN") terrain = TerrainType::MOUNTAIN;
            else terrain = TerrainType::FIELD;
            Tile* tile = map->getTile(tx, ty);
            tile->setTerrain(terrain);
            tile->setPlants(plants);
        } else if (line.find("CREATURE:") == 0 && map) {
            std::istringstream ss(line.substr(9));
            std::string token;
            std::getline(ss, token, ':');
            std::string type = token;
            std::getline(ss, token, ':');
            int cid = std::stoi(token);
            std::getline(ss, token, ':');
            std::string species = token;
            std::getline(ss, token, ':');
            int health = std::stoi(token);
            std::getline(ss, token, ':');
            int satiety = std::stoi(token);
            std::getline(ss, token, ':');
            int age = std::stoi(token);
            std::getline(ss, token, ':');
            int maxAge = std::stoi(token);
            std::getline(ss, token, ':');
            int speed = std::stoi(token);
            std::getline(ss, token, ':');
            int strength = std::stoi(token);
            std::getline(ss, token, ':');
            int fertility = std::stoi(token);
            std::getline(ss, token, ':');
            int cx = std::stoi(token);
            std::getline(ss, token, ':');
            int cy = std::stoi(token);
            std::getline(ss, token, ':');
            std::string habStr = token;
            HabitatType hab = HabitatType::TERRESTRIAL;
            if (habStr == "HYDROBIONT") hab = HabitatType::HYDROBIONT;
            else if (habStr == "AMPHIBIOUS") hab = HabitatType::AMPHIBIOUS;

            auto c = createCreatureFromType(type, species, health, satiety, maxAge, speed, strength, fertility, hab);
            if (c) {
                c->setPosition(cx, cy);
                try {
                    map->addCreature(c, cx, cy);
                    creatures.push_back(c);
                } catch (const EvolutionException& e) {
                }
            }
        } else if (line == "STATS_START") {
            std::string statsData;
            while (std::getline(file, line) && line != "STATS_END") {
                statsData += line + "\n";
            }
            stats.fromString(statsData);
        }
    }
    file.close();
    autoMode = false;
    speedDelay = 1000;
    std::cout << "Симуляция загружена\n";
}

void SimulationManager::exportStatsToCsv() {
    std::ofstream file("stats.csv");
    if (!file.is_open()) {
        throw FileException("Не удалось создать CSV файл");
    }
    file << "Вид,Численность,Рождено,Умерло,СрСкорость,СрСила,СрПлодовитость,СрМаксВозраст\n";
    auto st = stats.getStats();
    for (const auto& pair : st) {
        const auto& s = pair.second;
        file << pair.first << ","
             << s.currentCount << ","
             << s.totalBorn << ","
             << s.totalDied << ","
             << s.avgSpeed << ","
             << s.avgStrength << ","
             << s.avgFertility << ","
             << s.avgMaxAge << "\n";
    }
    file.close();
    std::cout << "Статистика экспортирована в stats.csv\n";
}

void SimulationManager::processCreatureActions() {
    auto shuffled = creatures;
    std::shuffle(shuffled.begin(), shuffled.end(), rng);

    for (const auto& c : shuffled) {
        if (!c || !c->isAlive()) continue;

        c->setSatiety(c->getSatiety() - 3);
        if (c->getSatiety() <= 0) {
            c->setSatiety(0);
            c->takeDamage(10);
            std::cout << c->getSpecies() << " (ID:" << c->getId() << ") голодает, здоровье: "
                      << c->getHealth() << "/100\n";
        }

        if (c->getHealth() <= 0) {
            c->setDeathCause(DeathCause::STARVATION);
            std::cout << c->getSpecies() << " (ID:" << c->getId() << ") умер от голода\n";
            continue;
        }

        c->ageUp();
        if (!c->isAlive()) {
            std::cout << c->getSpecies() << " (ID:" << c->getId() << ") умер от "
                      << c->getDeathCauseString() << "\n";
            continue;
        }

        Tile* tile = map->getTile(c->getX(), c->getY());
        if (!tile) continue;

        if (tile->getTerrain() == TerrainType::DESERT) {
            checkDesertDamage(c);
        }

        bool hungry = c->getSatiety() <= 50;
        auto partner = findPartner(c);

        std::shared_ptr<Creature> attackTarget = nullptr;
        if (c->canAttack()) {
            for (const auto& prey : tile->getCreatures()) {
                if (prey != c && prey->isAlive() && prey->getStrength() < c->getStrength()) {
                    bool canEat = false;
                    if (c->getDietType() == DietType::PREDATOR) {
                        canEat = (prey->getDietType() == DietType::HERBIVORE ||
                                  prey->getDietType() == DietType::OMNIVORE);
                    } else if (c->getDietType() == DietType::OMNIVORE) {
                        canEat = (prey->getDietType() == DietType::HERBIVORE ||
                                  prey->getDietType() == DietType::PREDATOR);
                    }
                    if (canEat) {
                        attackTarget = prey;
                        break;
                    }
                }
            }
        }

        bool canEatPlantsHere = c->canEatPlants() && tile->getPlants() > 0;
        bool hasFoodOrPrey = (attackTarget != nullptr) || canEatPlantsHere;

        std::vector<std::function<void()>> possibleActions;

        if (!hasFoodOrPrey && !partner) {
            if (hungry) {
                possibleActions.push_back([this, c, tile]() {
                    doMove(c, tile, findTargetForMove(c), "за едой");
                });
            }
            Tile* partnerTarget = findTargetForMoveReproduction(c);
            if (partnerTarget) {
                possibleActions.push_back([this, c, tile, partnerTarget]() {
                    doMove(c, tile, partnerTarget, "за партнером");
                });
            }
        } else if (hasFoodOrPrey && !partner) {
            Tile* partnerTarget = findTargetForMoveReproduction(c);
            if (partnerTarget) {
                possibleActions.push_back([this, c, tile, partnerTarget]() {
                    doMove(c, tile, partnerTarget, "за партнером");
                });
            }
            if (hungry) {
                if (attackTarget) {
                    possibleActions.push_back([this, c, attackTarget, tile]() {
                        doAttack(c, attackTarget, tile);
                    });
                } else {
                    possibleActions.push_back([c, tile]() {
                        int amount = std::min(tile->getPlants(), 20);
                        tile->removePlant(amount);
                        c->setSatiety(std::min(100, c->getSatiety() + amount));
                        c->heal(amount / 2);
                        std::cout << c->getSpecies() << " (ID:" << c->getId() << ") ест " << amount
                                  << " растений из клетки (" << c->getX() << "," << c->getY() << "). Голод "
                                  << c->getSpecies() << " (ID:" << c->getId() << ") " << c->getSatiety() << "/100\n";
                    });
                }
            }
        } else if (!hasFoodOrPrey && partner) {
            if (hungry) {
                possibleActions.push_back([this, c, tile]() {
                    doMove(c, tile, findTargetForMove(c), "за едой");
                });
            }
            possibleActions.push_back([this, c, partner, tile]() {
                doReproduction(c, partner, tile);
            });
        } else {
            if (hungry) {
                if (attackTarget) {
                    possibleActions.push_back([this, c, attackTarget, tile]() {
                        doAttack(c, attackTarget, tile);
                    });
                } else {
                    possibleActions.push_back([c, tile]() {
                        int amount = std::min(tile->getPlants(), 20);
                        tile->removePlant(amount);
                        c->setSatiety(std::min(100, c->getSatiety() + amount));
                        c->heal(amount / 2);
                        std::cout << c->getSpecies() << " (ID:" << c->getId() << ") ест " << amount
                                  << " растений из клетки (" << c->getX() << "," << c->getY() << "). Голод "
                                  << c->getSpecies() << " (ID:" << c->getId() << ") " << c->getSatiety() << "/100\n";
                    });
                }
            }
            possibleActions.push_back([this, c, partner, tile]() {
                doReproduction(c, partner, tile);
            });
        }

        if (possibleActions.empty()) {
            possibleActions.push_back([this, c, tile]() {
                bool moved = tryRandomMove(c, tile, "в поисках");
                if (!moved) {
                    std::cout << c->getSpecies() << " (ID:" << c->getId() << ") остается на месте в клетке ("
                              << c->getX() << "," << c->getY() << ")\n";
                }
            });
        }

        std::uniform_int_distribution<int> actionDist(0, (int)possibleActions.size() - 1);
        possibleActions[actionDist(rng)]();
    }
}

void SimulationManager::doAttack(const std::shared_ptr<Creature>& attacker,
                                  const std::shared_ptr<Creature>& prey,
                                  Tile* tile) {
    std::cout << attacker->getSpecies() << " (ID:" << attacker->getId() << ") напал на "
              << prey->getSpecies() << " (ID:" << prey->getId() << ") в клетке ("
              << attacker->getX() << "," << attacker->getY() << "). ";

    bool hid = false;
    if (prey->getDietType() == DietType::HERBIVORE) {
        std::uniform_int_distribution<int> hideDist(0, 99);
        if (hideDist(rng) < tile->getHideChance()) {
            hid = true;
            std::cout << prey->getSpecies() << " (ID:" << prey->getId()
                      << ") спрятался в укрытие и не получил урона\n";
        }
    }

    if (!hid) {
        int damage = attacker->getStrength() * 2;
        prey->takeDamage(damage);
        std::cout << prey->getSpecies() << " (ID:" << prey->getId()
                  << ") не успел спрятаться и получил урон " << damage
                  << " (оставшееся здоровье: " << prey->getHealth() << ")";

        if (!prey->isAlive()) {
            prey->setDeathCause(DeathCause::ATTACK);
            tile->removeCreature(prey.get());
            std::cout << ". " << prey->getSpecies() << " (ID:" << prey->getId()
                      << ") умер от " << attacker->getSpecies() << " (ID:" << attacker->getId() << ")";
            attacker->setSatiety(std::min(100, attacker->getSatiety() + 40));
            attacker->heal(10);
            std::cout << ". Голод " << attacker->getSpecies() << " (ID:" << attacker->getId() << ") "
                      << attacker->getSatiety() << "/100\n";
        } else {
            std::cout << "\n";
        }
    }
}

void SimulationManager::doReproduction(const std::shared_ptr<Creature>& c1,
                                         const std::shared_ptr<Creature>& c2,
                                         Tile* tile) {
    std::cout << "Размножение " << c1->getSpecies() << " (ID:" << c1->getId() << ") и "
              << c2->getSpecies() << " (ID:" << c2->getId() << ") в клетке ("
              << c1->getX() << "," << c1->getY() << ").\n";

    std::uniform_int_distribution<int> reproDist(0, 99);
    if (reproDist(rng) < c1->getFertility()) {
        c1->setSatiety(c1->getSatiety() - 20);
        c2->setSatiety(c2->getSatiety() - 20);

        int newHealth = mutateValue((c1->getHealth() + c2->getHealth()) / 2);
        int newMaxAge = mutateValue((c1->getMaxAge() + c2->getMaxAge()) / 2);
        int newSpeed = mutateValue((c1->getSpeed() + c2->getSpeed()) / 2);
        int newStrength = mutateValue((c1->getStrength() + c2->getStrength()) / 2);
        int newFertility = mutateValue((c1->getFertility() + c2->getFertility()) / 2);

        auto child = createCreatureFromType(
            c1->getDietType() == DietType::HERBIVORE ? "HERBIVORE" :
            c1->getDietType() == DietType::PREDATOR ? "PREDATOR" : "OMNIVORE",
            c1->getSpecies(), newHealth, 50, newMaxAge, newSpeed, newStrength, newFertility,
            c1->getHabitat());

        try {
            map->addCreature(child, c1->getX(), c1->getY());
            creatures.push_back(child);
            stats.recordBirth(child->getSpecies());
            std::cout << "Размножение успешно, родился " << child->getSpecies()
                      << " (ID:" << child->getId() << "). "
                      << "Здоровье: " << newHealth << ", Скорость: " << newSpeed
                      << ", Сила: " << newStrength << ", Плодовитость: " << newFertility
                      << ", Макс возраст: " << newMaxAge << "\n";
        } catch (const EvolutionException& e) {
            std::cout << "Размножение не успешно (нет места)\n";
        }
    } else {
        std::cout << "Размножение не успешно\n";
    }
}

void SimulationManager::doMove(const std::shared_ptr<Creature>& c,
                                Tile* currentTile,
                                Tile* target,
                                const std::string& reason) {
    bool moved = false;
    if (target) {
        int oldX = c->getX();
        int oldY = c->getY();
        int newX = oldX;
        int newY = oldY;

        if (target->getX() > oldX) newX++;
        else if (target->getX() < oldX) newX--;
        else if (target->getY() > oldY) newY++;
        else if (target->getY() < oldY) newY--;

        if (map->isValidPosition(newX, newY)) {
            Tile* newTile = map->getTile(newX, newY);
            if (c->canSurviveIn(newTile->getTerrain())) {
                currentTile->removeCreature(c.get());
                c->setPosition(newX, newY);
                newTile->addCreature(c);
                std::cout << c->getSpecies() << " (ID:" << c->getId() << ") идет " << reason
                          << " из клетки (" << oldX << "," << oldY << ") в клетку ("
                          << newX << "," << newY << ")\n";
                moved = true;
            }
        }
    }
    if (!moved) {
        moved = tryRandomMove(c, currentTile, reason);
    }
    if (!moved) {
        std::cout << c->getSpecies() << " (ID:" << c->getId() << ") остается на месте в клетке ("
                  << c->getX() << "," << c->getY() << ")\n";
    }
}

Tile* SimulationManager::findTargetForMoveReproduction(const std::shared_ptr<Creature>& c) const {
    if (!c || !c->isAlive()) return nullptr;

    std::shared_ptr<Creature> nearest = nullptr;
    double bestDist = std::numeric_limits<double>::max();
    int cx = c->getX();
    int cy = c->getY();

    for (const auto& other : creatures) {
        if (!other || !other->isAlive() || other == c) continue;
        if (other->getSpecies() != c->getSpecies()) continue;
        Tile* otherTile = map->getTile(other->getX(), other->getY());
        if (!otherTile || !c->canSurviveIn(otherTile->getTerrain())) continue;

        double dist = std::sqrt((other->getX() - cx) * (other->getX() - cx) +
                                (other->getY() - cy) * (other->getY() - cy));
        if (dist < bestDist && dist > 0) {
            bestDist = dist;
            nearest = other;
        }
    }
    if (nearest) {
        return map->getTile(nearest->getX(), nearest->getY());
    }
    return nullptr;
}

std::shared_ptr<Creature> SimulationManager::findPartner(const std::shared_ptr<Creature>& c) const {
    if (!c || !c->isAlive()) return nullptr;

    Tile* tile = map->getTile(c->getX(), c->getY());
    if (!tile) return nullptr;

    for (const auto& other : tile->getCreatures()) {
        if (other != c && other->isAlive() &&
            other->getSpecies() == c->getSpecies()) {
            return other;
        }
    }
    return nullptr;
}

Tile* SimulationManager::findTargetForMove(const std::shared_ptr<Creature>& c) const {
    if (!c || !c->isAlive()) return nullptr;

    if (c->getDietType() == DietType::HERBIVORE) {
        Tile* plant = map->findNearestPlant(c.get());
        if (plant && (plant->getX() != c->getX() || plant->getY() != c->getY())
            && c->canSurviveIn(plant->getTerrain())) {
            return plant;
        }
        auto partner = findPartner(c);
        if (partner && (partner->getX() != c->getX() || partner->getY() != c->getY())) {
            Tile* pt = map->getTile(partner->getX(), partner->getY());
            if (pt && c->canSurviveIn(pt->getTerrain())) return pt;
        }
    } else if (c->getDietType() == DietType::PREDATOR) {
        Creature* prey = map->findNearestPrey(c.get());
        if (prey && prey->isAlive() && (prey->getX() != c->getX() || prey->getY() != c->getY())) {
            Tile* pt = map->getTile(prey->getX(), prey->getY());
            if (pt && c->canSurviveIn(pt->getTerrain())) return pt;
        }
        auto partner = findPartner(c);
        if (partner && (partner->getX() != c->getX() || partner->getY() != c->getY())) {
            Tile* pt = map->getTile(partner->getX(), partner->getY());
            if (pt && c->canSurviveIn(pt->getTerrain())) return pt;
        }
    } else {
        Tile* plant = map->findNearestPlant(c.get());
        if (plant && (plant->getX() != c->getX() || plant->getY() != c->getY())
            && c->canSurviveIn(plant->getTerrain())) {
            return plant;
        }
        Creature* prey = map->findNearestPrey(c.get());
        if (prey && prey->isAlive() && (prey->getX() != c->getX() || prey->getY() != c->getY())) {
            Tile* pt = map->getTile(prey->getX(), prey->getY());
            if (pt && c->canSurviveIn(pt->getTerrain())) return pt;
        }
        auto partner = findPartner(c);
        if (partner && (partner->getX() != c->getX() || partner->getY() != c->getY())) {
            Tile* pt = map->getTile(partner->getX(), partner->getY());
            if (pt && c->canSurviveIn(pt->getTerrain())) return pt;
        }
    }
    return nullptr;
}

bool SimulationManager::tryRandomMove(const std::shared_ptr<Creature>& c, Tile* currentTile, const std::string& reason) {
    if (!c || !c->isAlive()) return false;

    int oldX = c->getX();
    int oldY = c->getY();
    std::vector<std::pair<int, int>> directions = {
        {0, -1}, {0, 1}, {-1, 0}, {1, 0}
    };
    std::shuffle(directions.begin(), directions.end(), rng);

    for (const auto& dir : directions) {
        int newX = oldX + dir.first;
        int newY = oldY + dir.second;
        if (map->isValidPosition(newX, newY)) {
            Tile* newTile = map->getTile(newX, newY);
            if (c->canSurviveIn(newTile->getTerrain())) {
                currentTile->removeCreature(c.get());
                c->setPosition(newX, newY);
                newTile->addCreature(c);
                std::cout << c->getSpecies() << " (ID:" << c->getId() << ") идет " << reason
                          << " из клетки (" << oldX << "," << oldY << ") в клетку ("
                          << newX << "," << newY << ")\n";
                return true;
            }
        }
    }
    return false;
}

void SimulationManager::checkEnvironmentDeaths(int x, int y, TerrainType newTerrain) {
    Tile* tile = map->getTile(x, y);
    auto toCheck = tile->getCreatures();
    for (auto& c : toCheck) {
        if (!c->canSurviveIn(newTerrain)) {
            c->setDeathCause(DeathCause::ENVIRONMENT);
            c->takeDamage(c->getHealth());
            std::string habitatStr;
            switch (c->getHabitat()) {
                case HabitatType::TERRESTRIAL: habitatStr = "сухопутное"; break;
                case HabitatType::HYDROBIONT: habitatStr = "гидробионт"; break;
                case HabitatType::AMPHIBIOUS: habitatStr = "земноводное"; break;
            }
            std::cout << c->getSpecies() << " (ID:" << c->getId() << ", " << habitatStr
                      << ") умер из-за изменения среды в клетке ("
                      << x << "," << y << ")\n";
            tile->removeCreature(c.get());
            auto it = std::find(creatures.begin(), creatures.end(), c);
            if (it != creatures.end()) {
                creatures.erase(it);
            }
            stats.recordDeath(c->getSpecies());
        }
    }
}

void SimulationManager::checkDesertDamage(const std::shared_ptr<Creature>& c) {
    if (!c || !c->isAlive()) return;
    int cx = c->getX();
    int cy = c->getY();
    bool hasWaterNearby = false;
    for (int dy = -1; dy <= 1 && !hasWaterNearby; ++dy) {
        for (int dx = -1; dx <= 1 && !hasWaterNearby; ++dx) {
            if (dx == 0 && dy == 0) continue;
            int nx = cx + dx;
            int ny = cy + dy;
            if (map->isValidPosition(nx, ny)) {
                if (map->getTile(nx, ny)->getTerrain() == TerrainType::WATER) {
                    hasWaterNearby = true;
                }
            }
        }
    }
    if (!hasWaterNearby) {
        c->takeDamage(5);
        std::cout << c->getSpecies() << " (ID:" << c->getId() << ") страдает от жажды в пустыне ("
                  << c->getX() << "," << c->getY() << "), здоровье: " << c->getHealth() << "/100\n";
        if (!c->isAlive()) {
            c->setDeathCause(DeathCause::ENVIRONMENT);
            std::cout << c->getSpecies() << " (ID:" << c->getId() << ") умер от жажды в пустыне\n";
        }
    }
}

void SimulationManager::clearCreatures() {
    creatures.clear();
}

std::shared_ptr<Creature> SimulationManager::findCreatureById(int id) const {
    for (const auto& c : creatures) {
        if (c && c->getId() == id) {
            return c;
        }
    }
    return nullptr;
}

int SimulationManager::mutateValue(int base) {
    std::uniform_int_distribution<int> dist(-10, 10);
    int change = base * dist(rng) / 100;
    int result = base + change;
    if (result < 1) result = 1;
    if (result > 100) result = 100;
    return result;
}

std::shared_ptr<Creature> SimulationManager::createCreatureFromType(const std::string& type, const std::string& species,
                                                   int health, int satiety, int maxAge, int speed,
                                                   int strength, int fertility, HabitatType habitat) {
    std::shared_ptr<Creature> c;
    if (type == "HERBIVORE") {
        c = std::make_shared<Herbivore>(species, health, satiety, maxAge, speed, strength, fertility);
    } else if (type == "PREDATOR") {
        c = std::make_shared<Predator>(species, health, satiety, maxAge, speed, strength, fertility);
    } else if (type == "OMNIVORE") {
        c = std::make_shared<Omnivore>(species, health, satiety, maxAge, speed, strength, fertility);
    }
    if (c) {
        c->setHabitat(habitat);
    }
    return c;
}

void SimulationManager::handleAutoModeKeys() {
    if (_kbhit()) {
        int ch = _getch();
        if (ch == 224) {
            ch = _getch();
            if (ch == 72) {
                speedDelay = std::max(100, speedDelay - 200);
                std::cout << "Скорость увеличена, задержка: " << speedDelay << " мс\n";
            } else if (ch == 80) {
                speedDelay += 200;
                std::cout << "Скорость уменьшена, задержка: " << speedDelay << " мс\n";
            }
        } else if (ch == 'q' || ch == 'Q') {
            autoMode = false;
            std::cout << "Автоматический режим выключен\n";
        }
    }
}

int SimulationManager::run(int lastAction) {
    bool running = true;
    while (running) {
        try {
            displayMainMenu();
            std::cout << "Выберите действие:\n";
            int mainChoice = getValidatedInt("", 0, 2);
            if (mainChoice == 0) {
                return 0;
            } else if (mainChoice == 1) {
                createNewSimulation();
            } else if (mainChoice == 2) {
                loadSimulation();
            }

            bool inSimulation = true;
            while (inSimulation) {
                if (autoMode) {
                    if (!nextDay()) {
                        resetSimulation();
                        autoMode = false;
                        inSimulation = false;
                        continue;
                    }
                    std::this_thread::sleep_for(std::chrono::milliseconds(speedDelay));
                    handleAutoModeKeys();
                    continue;
                }

                try {
                    displaySimulationMenu();
                    std::cout << "Выберите действие:\n";
                    int choice = getValidatedInt("", 0, 12);
                    switch (choice) {
                        case 1:
                            if (!nextDay()) {
                                resetSimulation();
                                inSimulation = false;
                            }
                            break;
                        case 2:
                            if (!nextMonth()) inSimulation = false;
                            break;
                        case 3:
                            toggleAutoMode();
                            break;
                        case 4:
                            showStatistics();
                            break;
                        case 5:
                            showMap();
                            break;
                        case 6:
                            showSpeciesInfo();
                            break;
                        case 7:
                            intervention();
                            break;
                        case 8:
                            saveSimulation();
                            break;
                        case 9:
                            showTopCreatures();
                            break;
                        case 10:
                            showPopulationChart();
                            break;
                        case 11:
                            showAllCreatures();
                            break;
                        case 12:
                            exportStatsToCsv();
                            break;
                        case 0:
                            resetSimulation();
                            inSimulation = false;
                            break;
                    }
                } catch (const EvolutionException& e) {
                    std::cerr << e.what() << "\n";
                }
            }
        } catch (const EvolutionException& e) {
            std::cerr << e.what() << "\n";
        }
    }
    return 0;
}

