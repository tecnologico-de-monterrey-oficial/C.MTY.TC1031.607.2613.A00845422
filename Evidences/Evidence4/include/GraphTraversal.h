#ifndef EVIDENCE4_GRAPH_TRAVERSAL_H
#define EVIDENCE4_GRAPH_TRAVERSAL_H

#include <queue>
#include <stdexcept>
#include <vector>

#include "Graph.h"

struct TraversalResult {
    std::vector<int> order;
    std::vector<int> levels;
    std::vector<int> unreachable;
};

inline bool cityComesBefore(
    const City& first,
    const City& second
) {
    if (first.normalizedName != second.normalizedName) {
        return first.normalizedName < second.normalizedName;
    }

    return first.originalName < second.originalName;
}

inline void sortCityIndexes(
    std::vector<int>& indexes,
    const std::vector<City>& cities
) {
    for (std::size_t i = 1; i < indexes.size(); i++) {
        const int current = indexes[i];
        std::size_t position = i;

        while (position > 0 &&
               cityComesBefore(
                   cities[current],
                   cities[indexes[position - 1]])) {
            indexes[position] = indexes[position - 1];
            position--;
        }

        indexes[position] = current;
    }
}

inline std::vector<int> alphabeticNeighbors(
    const Graph& graph,
    int cityIndex
) {
    const std::vector<std::vector<GraphEdge>>& adjacency =
        graph.adjacencyListView();

    std::vector<int> neighbors;

    for (const GraphEdge& edge : adjacency[cityIndex]) {
        if (edge.train.exists || edge.car.exists) {
            neighbors.push_back(edge.destination);
        }
    }

    sortCityIndexes(neighbors, graph.cities());
    return neighbors;
}

inline void addUnreachableCities(
    const Graph& graph,
    const std::vector<bool>& visited,
    TraversalResult& result
) {
    for (int city = 0; city < graph.cityCount(); city++) {
        if (!visited[city]) {
            result.unreachable.push_back(city);
        }
    }

    sortCityIndexes(result.unreachable, graph.cities());
}

inline TraversalResult breadthFirstSearch(
    const Graph& graph,
    const std::string& startName
) {
    const int start = graph.findCity(startName);

    if (start == -1) {
        throw std::invalid_argument(
            "La ciudad inicial no existe en el grafo"
        );
    }

    TraversalResult result;
    const int cityCount = graph.cityCount();
    std::vector<bool> visited(cityCount, false);
    std::queue<int> pending;

    result.levels.assign(cityCount, -1);
    visited[start] = true;
    result.levels[start] = 0;
    pending.push(start);

    while (!pending.empty()) {
        const int current = pending.front();
        pending.pop();
        result.order.push_back(current);

        const std::vector<int> neighbors =
            alphabeticNeighbors(graph, current);

        for (int neighbor : neighbors) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                result.levels[neighbor] = result.levels[current] + 1;
                pending.push(neighbor);
            }
        }
    }

    addUnreachableCities(graph, visited, result);
    return result;
}

inline void depthFirstVisit(
    const Graph& graph,
    int current,
    std::vector<bool>& visited,
    TraversalResult& result
) {
    visited[current] = true;
    result.order.push_back(current);

    const std::vector<int> neighbors =
        alphabeticNeighbors(graph, current);

    for (int neighbor : neighbors) {
        if (!visited[neighbor]) {
            depthFirstVisit(graph, neighbor, visited, result);
        }
    }
}

inline TraversalResult depthFirstSearch(
    const Graph& graph,
    const std::string& startName
) {
    const int start = graph.findCity(startName);

    if (start == -1) {
        throw std::invalid_argument(
            "La ciudad inicial no existe en el grafo"
        );
    }

    TraversalResult result;
    std::vector<bool> visited(graph.cityCount(), false);

    depthFirstVisit(graph, start, visited, result);
    addUnreachableCities(graph, visited, result);

    return result;
}

#endif