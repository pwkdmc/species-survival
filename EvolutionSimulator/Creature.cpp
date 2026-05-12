#include "Creature.h"

int Creature::nextId = 1;
int Creature::totalCreated = 0;

Creature::Creature(const std::string& species, int health, int satiety, int maxAge,
                   int speed, int strength, int fertility, DietType dietType,
                   HabitatType habitat)
    : id(nextId++), species(species), health(health), satiety(satiety), age(0),
      maxAge(maxAge), speed(speed), strength(strength), fertility(fertility),
      dietType(dietType), habitat(habitat), alive(true),
      deathCause(DeathCause::ALIVE), x(0), y(0), map(nullptr) {
    totalCreated++;
    std::cout << "\033[1;31mСоздан Creature ID=" << id
              << " (всего: " << totalCreated << ")\033[0m\n";
}

Creature::Creature(const Creature& other) {
    initFrom(other);
    totalCreated++;
    std::cout << "\033[1;31mСоздан Creature (копия) ID=" << id
              << " (всего: " << totalCreated << ")\033[0m\n";
}

Creature& Creature::operator=(const Creature& other) {
    if (this != &other) {
        species = other.species;
        health = other.health;
        satiety = other.satiety;
        age = other.age;
        maxAge = other.maxAge;
        speed = other.speed;
        strength = other.strength;
        fertility = other.fertility;
        dietType = other.dietType;
        alive = other.alive;
        x = other.x;
        y = other.y;
        map = other.map;
    }
    std::cout << "\033[1;31mПрисвоен Creature ID=" << id << "\033[0m\n";
    return *this;
}

Creature::~Creature() {
    std::cout << "\033[1;31mУдален Creature ID=" << id << "\033[0m\n";
}

void Creature::initFrom(const Creature& other) {
    id = nextId++;
    species = other.species;
    health = other.health;
    satiety = other.satiety;
    age = other.age;
    maxAge = other.maxAge;
    speed = other.speed;
    strength = other.strength;
    fertility = other.fertility;
    dietType = other.dietType;
    habitat = other.habitat;
    alive = other.alive;
    deathCause = other.deathCause;
    x = other.x;
    y = other.y;
    map = other.map;
}

void Creature::ageUp() {
    if (!alive) {
        return;
    }
    age++;
    if (age >= maxAge) {
        alive = false;
        health = 0;
        deathCause = DeathCause::OLD_AGE;
    }
}

std::string Creature::getInfo() const {
    std::string habStr;
    switch (habitat) {
        case HabitatType::TERRESTRIAL: habStr = "сухопутное"; break;
        case HabitatType::HYDROBIONT: habStr = "гидробионт"; break;
        case HabitatType::AMPHIBIOUS: habStr = "земноводное"; break;
    }
    return "ID=" + std::to_string(id) + " Вид=" + species
        + " Здоровье=" + std::to_string(health)
        + " Сытость=" + std::to_string(satiety)
        + " Возраст=" + std::to_string(age) + "/" + std::to_string(maxAge)
        + " Скорость=" + std::to_string(speed)
        + " Сила=" + std::to_string(strength)
        + " Плодовитость=" + std::to_string(fertility)
        + " Среда=" + habStr;
}

bool Creature::isAlive() const {
    return alive && health > 0;
}

int Creature::getId() const { return id; }
std::string Creature::getSpecies() const { return species; }
int Creature::getHealth() const { return health; }
int Creature::getSatiety() const { return satiety; }
int Creature::getAge() const { return age; }
int Creature::getMaxAge() const { return maxAge; }
int Creature::getSpeed() const { return speed; }
int Creature::getStrength() const { return strength; }
int Creature::getFertility() const { return fertility; }
DietType Creature::getDietType() const { return dietType; }
HabitatType Creature::getHabitat() const { return habitat; }
void Creature::setHabitat(HabitatType h) { habitat = h; }

DeathCause Creature::getDeathCause() const { return deathCause; }

std::string Creature::getDeathCauseString() const {
    switch (deathCause) {
        case DeathCause::STARVATION: return "голод";
        case DeathCause::OLD_AGE: return "старость";
        case DeathCause::ATTACK: return "атака";
        case DeathCause::ENVIRONMENT: return "среда";
        default: return "неизвестно";
    }
}

void Creature::setDeathCause(DeathCause cause) {
    deathCause = cause;
}

bool Creature::canSurviveIn(TerrainType terrain) const {
    switch (habitat) {
        case HabitatType::TERRESTRIAL:
            return terrain != TerrainType::WATER && terrain != TerrainType::MOUNTAIN;
        case HabitatType::HYDROBIONT:
            return terrain == TerrainType::WATER;
        case HabitatType::AMPHIBIOUS:
            return terrain != TerrainType::MOUNTAIN;
    }
    return false;
}

bool Creature::canEatPlants() const {
    return dietType == DietType::HERBIVORE || dietType == DietType::OMNIVORE;
}

bool Creature::canAttack() const {
    return dietType == DietType::PREDATOR || dietType == DietType::OMNIVORE;
}

std::string Creature::getTypeName() const {
    switch (dietType) {
        case DietType::HERBIVORE: return "Травоядное";
        case DietType::PREDATOR: return "Хищник";
        case DietType::OMNIVORE: return "Всеядное";
    }
    return "Неизвестно";
}

void Creature::setHealth(int value) {
    health = value;
    if (health < 0) health = 0;
    if (health > 100) health = 100;
}

void Creature::takeDamage(int amount) {
    health -= amount;
    if (health < 0) health = 0;
    if (health <= 0) {
        alive = false;
    }
}

void Creature::heal(int amount) {
    health += amount;
    if (health > 100) health = 100;
}

void Creature::setSatiety(int value) {
    satiety = value;
    if (satiety < 0) satiety = 0;
    if (satiety > 100) satiety = 100;
}

void Creature::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

void Creature::setMap(Map* m) {
    map = m;
}

int Creature::getX() const { return x; }
int Creature::getY() const { return y; }

void Creature::increaseHunger(int amount) {
    satiety -= amount;
    if (satiety < 0) {
        satiety = 0;
        health -= 5;
        if (health < 0) health = 0;
    }
}

int Creature::getTotalCreated() { return totalCreated; }
void Creature::resetTotalCreated() { totalCreated = 0; }
