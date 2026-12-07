#ifndef EVIDENCE4_CITY_SORTING_H
#define EVIDENCE4_CITY_SORTING_H

#include <cstddef>
#include <vector>

#include "Graph.h"
#include "Heap.h"
#include "GraphTraversal.h"

struct CityIndexCompare {
    const std::vector<City>* cities = nullptr;

    bool operator()(int firstIndex, int secondIndex) const {
        return cityComesBefore(
            (*cities)[firstIndex],
            (*cities)[secondIndex]
        );
    }
};

struct CitySortResult {
    std::vector<int> indexes;
    std::size_t comparisons = 0;
};

// Ordena índices con el heap propio y cuenta sus comparaciones.
inline CitySortResult heapSortCityIndexes(const Graph& graph) {
    CitySortResult result;
    const std::vector<City>& cities = graph.cities();
    CityIndexCompare compare{&cities};
    Heap<int, CityIndexCompare> heap(compare);

    for (int index = 0; index < graph.cityCount(); index++) {
        heap.push(index);
    }

    result.indexes.reserve(heap.size());

    while (!heap.empty()) {
        result.indexes.push_back(heap.pop());
    }

    result.comparisons = heap.comparisons();
    return result;
}

#endif