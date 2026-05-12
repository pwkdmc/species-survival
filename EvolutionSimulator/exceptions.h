#ifndef EVOLUTION_EXCEPTIONS_H
#define EVOLUTION_EXCEPTIONS_H

#include <stdexcept>
#include <string>

class EvolutionException : public std::runtime_error {
public:
    explicit EvolutionException(const std::string& message)
        : std::runtime_error(message) {}
};

class InputException : public EvolutionException {
public:
    explicit InputException(const std::string& message)
        : EvolutionException("Ошибка: " + message) {}
};

class MapBoundaryException : public EvolutionException {
public:
    explicit MapBoundaryException(const std::string& message)
        : EvolutionException("Ошибка: " + message) {}
};

class CreatureNotFoundException : public EvolutionException {
public:
    explicit CreatureNotFoundException(const std::string& message)
        : EvolutionException("Ошибка: " + message) {}
};

class NoFoodException : public EvolutionException {
public:
    explicit NoFoodException(const std::string& message)
        : EvolutionException("Ошибка: " + message) {}
};

class ExtinctSpeciesException : public EvolutionException {
public:
    explicit ExtinctSpeciesException(const std::string& species)
        : EvolutionException("Ошибка: Вид " + species + " вымер") {}
};

class InvalidActionException : public EvolutionException {
public:
    explicit InvalidActionException(const std::string& message)
        : EvolutionException("Ошибка: " + message) {}
};

class FileException : public EvolutionException {
public:
    explicit FileException(const std::string& message)
        : EvolutionException("Ошибка: " + message) {}
};

#endif
