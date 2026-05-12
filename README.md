# Evolutionary Simulator 🧬
A C++ ecosystem simulation with polymorphic creatures, terrain-based maps, AI-driven behavior, genetic mutation, reproduction, and comprehensive statistics tracking. Features a grid-based world where herbivores, predators, and omnivores interact, evolve, and compete for survival.
## 🌟 Overview
This project models an artificial ecosystem on a 2D grid map with distinct terrain types. Creatures exhibit autonomous behavior — seeking food, hunting prey, finding partners, and reproducing. Offspring inherit traits with random mutation, enabling evolutionary dynamics. The simulation includes weather events, player intervention, save/load functionality, and detailed statistics with population charts.
## 🧩 Key Features
### 🗺️ World & Terrain
- **5 terrain types**: Forest, Field, Desert, Water, Mountain
- Each tile has plant capacity, regeneration rate, movement cost, and hide chance
- Mountains are impassable; water only habitable by aquatic life
- Plants grow each day at terrain-dependent rates
### 🐾 Creature Types
| Type | Diet | Behavior |
|------|------|----------|
| **Herbivore** | Plants only | Seeks nearest plant tile, flees from predators |
| **Predator** | Herbivores & Omnivores | Hunts weaker creatures, stronger ones fight back |
| **Omnivore** | Plants + weaker creatures | Opportunistic — eats plants or attacks if stronger |
### 🧠 AI Behavior System
Each creature evaluates its situation and chooses from weighted actions:
1. **Hungry + food available** → Eat (plants or attack prey)
2. **Hungry + no food** → Move toward nearest food source
3. **Partner on same tile** → Reproduce (fertility-based chance)
4. **Partner elsewhere** → Move toward partner
5. **Nothing to do** → Random movement

Actions are randomized when multiple options exist, creating natural variation.
### 🧬 Evolution & Genetics
- **Reproduction**: Two creatures of same species on same tile can breed
- **Inheritance**: Child stats are average of parents with ±10% mutation
- **Mutated traits**: Health, max age, speed, strength, fertility
- Species adapt over generations through natural selection
### 🌍 Environmental Factors
- **Desert damage**: Creatures lose health without adjacent water
- **Hide mechanics**: Prey can hide in forests (70% chance) to avoid attacks
- **Weather events**: Random droughts, rain, fires, floods
- **Terrain change death**: Creatures die if terrain becomes uninhabitable
### 🏥 Three Habitat Types
- **Terrestrial**: Lives on land (not water or mountains)
- **Hydrobiont**: Lives only in water
- **Amphibious**: Lives anywhere except mountains
### 📊 Statistics & Visualization
- **General stats**: Population, births, deaths per species
- **Species detail**: Average/max/min speed, strength, fertility
- **Population chart**: ASCII bar graph showing population trends over time
- **Top creatures**: Leaderboards by speed, strength, health, or age
- **CSV export**: Full statistics exportable for external analysis
### 🎮 Player Intervention
- Add custom creatures with full stat customization
- Remove specific creatures by ID
- Change terrain type on any tile
- Modify plant amounts per tile
- Trigger random events manually
### 💾 Persistence
- **Save/Load**: Full simulation state to text file
- Saves map terrain, all creatures with stats, day counter, statistics history
### Key Design Patterns
| Pattern | Implementation |
|---------|---------------|
| **Polymorphism** | `Creature` base with virtual `move()`, `eat()`, `reproduce()` |
| **Prototype/Clone** | `clone()` for copying creatures |
| **Observer-like** | `executeWithCallback` pattern (from previous project style) |
| **Strategy** | Different movement/eating behaviors per diet type |
| **Factory** | `createCreatureFromType()` with type string dispatch |
## 🎯 Simulation Flow
### Daily Cycle
```
Day N
  ├── Weather check (10% chance of drought/rain)
  ├── Plant regeneration (tile-dependent rate)
  ├── Process each creature (random order):
  │   ├── Decrease satiety (-3)
  │   ├── Starvation check (0 satiety → health damage)
  │   ├── Aging (death at max age)
  │   ├── Desert damage check
  │   ├── Evaluate situation:
  │   │   ├── Hungry? Find food
  │   │   ├── Partner nearby? Reproduce
  │   │   └── Move toward goal or randomly
  │   └── Execute chosen action
  ├── Remove dead creatures
  └── Update statistics
```
### Reproduction
```
Two same-species creatures on same tile
  ↓
Fertility check (random < fertility%)
  ↓ Success
Parents lose 20 satiety each
  ↓
Child inherits:
  Health = mutate(avg of parents)
  MaxAge = mutate(avg of parents)
  Speed  = mutate(avg of parents)
  Strength = mutate(avg of parents)
  Fertility = mutate(avg of parents)
  Diet/Habitat = same as parents
```
## 📄 License
The project is intended for educational purposes. It can be used and modified freely.