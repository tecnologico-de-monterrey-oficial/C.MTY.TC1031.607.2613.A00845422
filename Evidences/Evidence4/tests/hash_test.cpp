#include <iostream>

#include "CityHashTable.h"
#include "NameNormalizer.h"

bool check(const char* name, bool condition) {
    std::cout << name << " | "
              << (condition ? "OK" : "FALLO") << '\n';

    return condition;
}

int main() {
    bool passed = true;

    passed &= check(
        "Normalizacion de Malaga",
        normalizeCityName("Málaga") == "malaga"
    );

    passed &= check(
        "Normalizacion de Ostersund",
        normalizeCityName("Östersund") == "ostersund"
    );

    CityHashTable cities;

    HashInsertResult malaga = cities.insert("Málaga", 4);
    HashInsertResult ostersund = cities.insert("Östersund", 7);

    passed &= check("Insercion de Malaga", malaga.inserted);
    passed &= check("Insercion de Ostersund", ostersund.inserted);

    HashSearchResult malagaSearch = cities.search("MALAGA");
    HashSearchResult ostersundSearch = cities.search("ostersund");

    passed &= check(
        "Busqueda de Malaga sin acento",
        malagaSearch.found && malagaSearch.value == 4
    );

    passed &= check(
        "Busqueda de Ostersund en minusculas",
        ostersundSearch.found && ostersundSearch.value == 7
    );

    CityHashTable collisions;

    collisions.insert("a", 1);
    collisions.insert("l", 2);

    HashSearchResult collisionSearch = collisions.search("l");

    passed &= check(
        "Busqueda en una lista con colision",
        collisionSearch.found &&
        collisionSearch.value == 2 &&
        collisionSearch.comparisons == 2
    );

    CityHashTable rehashing;

    for (int index = 0; index < 9; index++) {
        rehashing.insert("city" + std::to_string(index), index);
    }

    HashTableStats stats = rehashing.stats();

    passed &= check("Rehash al superar alfa 0.75", stats.rehashes == 1);
    passed &= check("Tamano primo despues del rehash", stats.m == 23);
    passed &= check("Cantidad de elementos tras rehash", stats.n == 9);

    std::cout << "\nEstadisticas de la tabla:\n"
              << "  m: " << stats.m << '\n'
              << "  n: " << stats.n << '\n'
              << "  alfa: " << stats.loadFactor << '\n'
              << "  casillas vacias: " << stats.emptyBuckets << '\n'
              << "  lista mas larga: " << stats.longestList << '\n'
              << "  rehashes: " << stats.rehashes << '\n'
              << "  promedio de busqueda exitosa: "
              << stats.averageSuccessfulSearch << '\n';

    return passed ? 0 : 1;
}