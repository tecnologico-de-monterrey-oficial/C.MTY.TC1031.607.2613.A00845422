#ifndef EVIDENCE4_CITY_H
#define EVIDENCE4_CITY_H

#include <string>

// Guarda el nombre que se mostrará y la clave usada para buscar la ciudad.
struct City {
    std::string originalName;
    std::string normalizedName;

    City() = default;

    City(const std::string& original, const std::string& normalized)
        : originalName(original), normalizedName(normalized) {}
};

#endif