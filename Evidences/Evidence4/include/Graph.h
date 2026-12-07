#ifndef EVIDENCE4_GRAPH_H
#define EVIDENCE4_GRAPH_H

#include <stdexcept>
#include <string>
#include <vector>

#include "City.h"
#include "CityHashTable.h"
#include "Route.h"

struct GraphEdge {
    int destination = -1;
    TransportData train;
    TransportData car;
};

// Grafo dirigido representado mediante listas de adyacencia.
class Graph {
private:
    std::vector<City> vertices;
    std::vector<std::vector<GraphEdge>> adjacencyList;
    CityHashTable vertexIndex;

    int addCity(const std::string& originalName) {
        const HashSearchResult existing = vertexIndex.search(originalName);

        if (existing.found) {
            return existing.value;
        }

        const int index = static_cast<int>(vertices.size());
        const std::string normalizedName =
            normalizeCityName(originalName);

        vertices.emplace_back(originalName, normalizedName);
        adjacencyList.emplace_back();
        vertexIndex.insert(originalName, index);

        return index;
    }

public:
    Graph() = default;

    explicit Graph(const std::vector<Route>& routes) {
        addRoutes(routes);
    }

    int findCity(const std::string& cityName) const {
        const HashSearchResult result = vertexIndex.search(cityName);
        return result.found ? result.value : -1;
    }

    bool addRoute(const Route& route) {
        const std::string normalizedOrigin =
            normalizeCityName(route.origin);
        const std::string normalizedDestination =
            normalizeCityName(route.destination);

        if (normalizedOrigin.empty() ||
            normalizedDestination.empty()) {
            throw std::invalid_argument(
                "El origen y destino deben tener nombre"
            );
        }

        if (normalizedOrigin == normalizedDestination) {
            throw std::invalid_argument(
                "El origen y el destino deben ser ciudades distintas"
            );
        }

        const int originIndex = addCity(route.origin);
        const int destinationIndex = addCity(route.destination);

        for (const GraphEdge& edge : adjacencyList[originIndex]) {
            if (edge.destination == destinationIndex) {
                return false;
            }
        }

        adjacencyList[originIndex].push_back({
            destinationIndex,
            route.train,
            route.car
        });

        return true;
    }

    void addRoutes(const std::vector<Route>& routes) {
        for (const Route& route : routes) {
            addRoute(route);
        }
    }

    int cityCount() const {
        return static_cast<int>(vertices.size());
    }

    int routeCount() const {
        int count = 0;

        for (const std::vector<GraphEdge>& edges : adjacencyList) {
            count += static_cast<int>(edges.size());
        }

        return count;
    }

    const std::vector<City>& cities() const {
        return vertices;
    }

    const std::vector<std::vector<GraphEdge>>& adjacencyListView() const {
        return adjacencyList;
    }

    HashTableStats hashStats() const {
        return vertexIndex.stats();
    }
};

#endif