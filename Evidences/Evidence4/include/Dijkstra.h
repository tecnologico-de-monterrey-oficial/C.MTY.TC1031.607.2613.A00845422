#ifndef EVIDENCE4_DIJKSTRA_H
#define EVIDENCE4_DIJKSTRA_H

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Graph.h"
#include "Heap.h"

enum class TransportMode {
    Train,
    Car
};

enum class RouteMetric {
    Kilometers,
    Minutes
};

struct DijkstraStats {
    std::size_t pushes = 0;
    std::size_t pops = 0;
    std::size_t discardedPops = 0;
    std::size_t relaxations = 0;
};

struct DijkstraResult {
    bool found = false;
    std::vector<int> path;
    long long totalDistanceKm = 0;
    long long totalTimeMinutes = 0;
    int legs = 0;
    DijkstraStats stats;
};

struct DijkstraQueueEntry {
    int city = -1;
    long long cost = 0;
};

struct DijkstraQueueCompare {
    const Graph* graph = nullptr;

    bool operator()(
        const DijkstraQueueEntry& first,
        const DijkstraQueueEntry& second
    ) const {
        if (first.cost != second.cost) {
            return first.cost < second.cost;
        }

        const City& firstCity = graph->cities()[first.city];
        const City& secondCity = graph->cities()[second.city];

        if (firstCity.normalizedName != secondCity.normalizedName) {
            return firstCity.normalizedName <
                   secondCity.normalizedName;
        }

        return firstCity.originalName < secondCity.originalName;
    }
};

inline const TransportData* getTransportData(
    const GraphEdge& edge,
    TransportMode mode
) {
    if (mode == TransportMode::Train) {
        return &edge.train;
    }

    return &edge.car;
}

inline long long getEdgeWeight(
    const TransportData& transport,
    RouteMetric metric
) {
    if (metric == RouteMetric::Kilometers) {
        return transport.distanceKm;
    }

    return transport.timeMinutes;
}

inline DijkstraResult dijkstra(
    const Graph& graph,
    const std::string& originName,
    const std::string& destinationName,
    TransportMode mode,
    RouteMetric metric
) {
    const int origin = graph.findCity(originName);
    const int destination = graph.findCity(destinationName);

    if (origin == -1) {
        throw std::invalid_argument(
            "La ciudad de origen no existe en el grafo"
        );
    }

    if (destination == -1) {
        throw std::invalid_argument(
            "La ciudad de destino no existe en el grafo"
        );
    }

    DijkstraResult result;
    const int cityCount = graph.cityCount();
    const long long infinity =
        std::numeric_limits<long long>::max() / 4;

    std::vector<long long> distances(cityCount, infinity);
    std::vector<int> previous(cityCount, -1);
    const std::vector<std::vector<GraphEdge>>& adjacency =
        graph.adjacencyListView();

    DijkstraQueueCompare compare{&graph};
    Heap<DijkstraQueueEntry, DijkstraQueueCompare> pending(compare);

    distances[origin] = 0;
    pending.push({origin, 0});
    result.stats.pushes++;

    while (!pending.empty()) {
        const DijkstraQueueEntry current = pending.pop();
        result.stats.pops++;

        if (current.cost != distances[current.city]) {
            result.stats.discardedPops++;
            continue;
        }

        for (const GraphEdge& edge : adjacency[current.city]) {
            const TransportData* transport =
                getTransportData(edge, mode);

            if (transport == nullptr || !transport->exists) {
                continue;
            }

            result.stats.relaxations++;

            const long long weight = getEdgeWeight(*transport, metric);
            const long long newCost = current.cost + weight;

            if (newCost < distances[edge.destination]) {
                distances[edge.destination] = newCost;
                previous[edge.destination] = current.city;

                pending.push({edge.destination, newCost});
                result.stats.pushes++;
            }
        }
    }

    if (distances[destination] == infinity) {
        return result;
    }

    std::vector<int> reversePath;
    int current = destination;

    while (current != -1) {
        reversePath.push_back(current);

        if (current == origin) {
            break;
        }

        current = previous[current];
    }

    if (reversePath.empty() || reversePath.back() != origin) {
        return result;
    }

    for (std::size_t left = 0, right = reversePath.size() - 1;
         left < right;
         left++, right--) {
        std::swap(reversePath[left], reversePath[right]);
    }

    result.path = reversePath;
    result.found = true;
    result.legs = static_cast<int>(result.path.size()) - 1;

    for (std::size_t index = 0; index + 1 < result.path.size(); index++) {
        const int from = result.path[index];
        const int to = result.path[index + 1];

        for (const GraphEdge& edge : adjacency[from]) {
            if (edge.destination != to) {
                continue;
            }

            const TransportData* transport =
                getTransportData(edge, mode);

            if (transport != nullptr && transport->exists) {
                result.totalDistanceKm += transport->distanceKm;
                result.totalTimeMinutes += transport->timeMinutes;
                break;
            }
        }
    }

    return result;
}

#endif