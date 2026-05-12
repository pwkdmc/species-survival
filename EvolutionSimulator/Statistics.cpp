#include "Statistics.h"
#include "Creature.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <sstream>

void Statistics::update(const std::vector<std::shared_ptr<Creature>>& creatures) {
    std::map<std::string, SpeciesStats> oldStats = stats;
    stats.clear();

    for (const auto& c : creatures) {
        if (!c || !c->isAlive()) {
            continue;
        }
        std::string sp = c->getSpecies();
        auto& s = stats[sp];
        s.currentCount++;
        s.avgSpeed += c->getSpeed();
        s.avgStrength += c->getStrength();
        s.avgFertility += c->getFertility();
        s.avgMaxAge += c->getMaxAge();
        if (s.currentCount == 1) {
            s.minSpeed = c->getSpeed();
            s.maxSpeed = c->getSpeed();
            s.minStrength = c->getStrength();
            s.maxStrength = c->getStrength();
        } else {
            s.minSpeed = std::min(s.minSpeed, c->getSpeed());
            s.maxSpeed = std::max(s.maxSpeed, c->getSpeed());
            s.minStrength = std::min(s.minStrength, c->getStrength());
            s.maxStrength = std::max(s.maxStrength, c->getStrength());
        }
    }

    for (auto& pair : stats) {
        auto& s = pair.second;
        if (s.currentCount > 0) {
            s.avgSpeed /= s.currentCount;
            s.avgStrength /= s.currentCount;
            s.avgFertility /= s.currentCount;
            s.avgMaxAge /= s.currentCount;
        }
        auto it = oldStats.find(pair.first);
        if (it != oldStats.end()) {
            s.totalBorn = it->second.totalBorn;
            s.totalDied = it->second.totalDied;
        }
        populationHistory[pair.first].push_back(s.currentCount);
    }

    for (const auto& pair : oldStats) {
        if (stats.find(pair.first) == stats.end()) {
            stats[pair.first] = pair.second;
            stats[pair.first].currentCount = 0;
            populationHistory[pair.first].push_back(0);
        }
    }
}

void Statistics::recordBirth(const std::string& species) {
    stats[species].totalBorn++;
}

void Statistics::recordDeath(const std::string& species) {
    stats[species].totalDied++;
}

void Statistics::displayGeneral() const {
    if (stats.empty()) {
        std::cout << "Нет данных для отображения\n";
        return;
    }
    std::cout << "= Общая статистика =\n";
    for (const auto& pair : stats) {
        const auto& s = pair.second;
        std::cout << "Вид: " << pair.first
                  << " Численность: " << s.currentCount
                  << " Рождено: " << s.totalBorn
                  << " Умерло: " << s.totalDied
                  << " Ср скорость: " << std::fixed << std::setprecision(1) << s.avgSpeed
                  << " Ср сила: " << s.avgStrength << "\n";
    }
}

void Statistics::displaySpecies(const std::string& species) const {
    auto it = stats.find(species);
    if (it == stats.end()) {
        std::cout << "Вид " << species << " не найден\n";
        return;
    }
    const auto& s = it->second;
    std::cout << "= Статистика вида " << species << " =\n";
    std::cout << "Текущая численность: " << s.currentCount << "\n";
    std::cout << "Всего рождено: " << s.totalBorn << "\n";
    std::cout << "Всего умерло: " << s.totalDied << "\n";
    std::cout << "Средняя скорость: " << s.avgSpeed << "\n";
    std::cout << "Средняя сила: " << s.avgStrength << "\n";
    std::cout << "Средняя плодовитость: " << s.avgFertility << "\n";
    std::cout << "Средний макс возраст: " << s.avgMaxAge << "\n";
    std::cout << "Скорость: " << s.minSpeed << " - " << s.maxSpeed << "\n";
    std::cout << "Сила: " << s.minStrength << " - " << s.maxStrength << "\n";
}

void Statistics::displayTopCreatures(const std::vector<std::shared_ptr<Creature>>& creatures, const std::string& by) const {
    std::vector<std::shared_ptr<Creature>> sorted;
    for (const auto& c : creatures) {
        if (c && c->isAlive()) {
            sorted.push_back(c);
        }
    }
    if (sorted.empty()) {
        std::cout << "Нет живых существ\n";
        return;
    }
    if (by == "speed") {
        std::sort(sorted.begin(), sorted.end(), [](const std::shared_ptr<Creature>& a, const std::shared_ptr<Creature>& b) {
            return a->getSpeed() > b->getSpeed();
        });
        std::cout << "= Топ по скорости =\n";
    } else if (by == "strength") {
        std::sort(sorted.begin(), sorted.end(), [](const std::shared_ptr<Creature>& a, const std::shared_ptr<Creature>& b) {
            return a->getStrength() > b->getStrength();
        });
        std::cout << "= Топ по силе =\n";
    } else if (by == "health") {
        std::sort(sorted.begin(), sorted.end(), [](const std::shared_ptr<Creature>& a, const std::shared_ptr<Creature>& b) {
            return a->getHealth() > b->getHealth();
        });
        std::cout << "= Топ по здоровью =\n";
    } else if (by == "age") {
        std::sort(sorted.begin(), sorted.end(), [](const std::shared_ptr<Creature>& a, const std::shared_ptr<Creature>& b) {
            return a->getAge() > b->getAge();
        });
        std::cout << "= Топ по возрасту =\n";
    } else {
        std::cout << "Неизвестный критерий\n";
        return;
    }
    int limit = std::min((int)sorted.size(), 5);
    for (int i = 0; i < limit; ++i) {
        std::cout << (i + 1) << ". " << sorted[i]->getInfo() << "\n";
    }
}

void Statistics::displayPopulationChart() const {
    if (populationHistory.empty()) {
        std::cout << "Нет данных для графика\n";
        return;
    }
    std::cout << "= График популяций =\n";
    for (const auto& pair : populationHistory) {
        std::cout << pair.first << ": ";
        for (int val : pair.second) {
            int bars = val / 2;
            if (bars > 50) {
                bars = 50;
            }
            for (int i = 0; i < bars; ++i) {
                std::cout << "#";
            }
            std::cout << " " << val << " | ";
        }
        std::cout << "\n";
    }
}

bool Statistics::hasSpecies(const std::string& species) const {
    return stats.find(species) != stats.end();
}

const std::map<std::string, Statistics::SpeciesStats>& Statistics::getStats() const {
    return stats;
}

void Statistics::clear() {
    stats.clear();
    populationHistory.clear();
}

std::string Statistics::toString() const {
    std::ostringstream oss;
    for (const auto& pair : stats) {
        const auto& s = pair.second;
        oss << pair.first << ":"
            << s.currentCount << ":"
            << s.totalBorn << ":"
            << s.totalDied << "\n";
    }
    return oss.str();
}

void Statistics::fromString(const std::string& data) {
    stats.clear();
    std::istringstream iss(data);
    std::string line;
    while (std::getline(iss, line)) {
        if (line.empty()) continue;
        std::istringstream lss(line);
        std::string species;
        std::getline(lss, species, ':');
        SpeciesStats s = {};
        std::string token;
        std::getline(lss, token, ':');
        s.currentCount = std::stoi(token);
        std::getline(lss, token, ':');
        s.totalBorn = std::stoi(token);
        std::getline(lss, token, ':');
        s.totalDied = std::stoi(token);
        stats[species] = s;
    }
}
