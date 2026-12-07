#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "Dijkstra.h"
#include "Graph.h"

Route makeRoute(
    const std::string& origin,
    const std::string& destination,
    int trainDistance,
    int trainMinutes,
    bool hasCar = false,
    int carDistance = 0,
    int carMinutes = 0
) {
    Route route;
    route.origin = origin;
    route.destination = destination;

    route.train.exists = true;
    route.train.distanceKm = trainDistance;
    route.train.timeMinutes = trainMinutes;

    route.car.exists = hasCar;
    route.car.distanceKm = carDistance;
    route.car.timeMinutes = carMinutes;

    return route;
}

std::vector<std::string> pathNames(
    const Graph& graph,
    const std::vector<int>& path
) {
    std::vector<std::string> names;

    for (int cityIndex : path) {
        names.push_back(graph.cities()[cityIndex].originalName);
    }

    return names;
}

bool check(const char* name, bool condition) {
    std::cout << name << " | "
              << (condition ? "OK" : "FALLO") << '\n';

    return condition;
}

void printStats(const DijkstraStats& stats) {
    std::cout << "  Push: " << stats.pushes << '\n'
              << "  Pop: " << stats.pops << '\n'
              << "  Pop descartados: " << stats.discardedPops << '\n'
              << "  Relajaciones: " << stats.relaxations << '\n';
}

int main() {
    const std::vector<Route> routes = {
        makeRoute("A", "B", 10, 50, true, 4, 90),
        makeRoute("A", "C", 2, 5),
        makeRoute("C", "B", 1, 5),
        makeRoute("B", "D", 2, 5, true, 4, 30),
        makeRoute("C", "D", 20, 1)
    };

    const Graph graph(routes);
    bool passed = true;

    const DijkstraResult shortestTrain = dijkstra(
        graph,
        "A",
        "D",
        TransportMode::Train,
        RouteMetric::Kilometers
    );

    const DijkstraResult fastestTrain = dijkstra(
        graph,
        "A",
        "D",
        TransportMode::Train,
        RouteMetric::Minutes
    );

    const DijkstraResult shortestCar = dijkstra(
        graph,
        "A",
        "D",
        TransportMode::Car,
        RouteMetric::Kilometers
    );

    const std::vector<std::string> expectedShortestTrain = {
        "A", "C", "B", "D"
    };

    const std::vector<std::string> expectedFastestTrain = {
        "A", "C", "D"
    };

    const std::vector<std::string> expectedCar = {
        "A", "B", "D"
    };

    passed &= check(
        "Dijkstra por kilometros en tren",
        shortestTrain.found &&
        pathNames(graph, shortestTrain.path) == expectedShortestTrain &&
        shortestTrain.totalDistanceKm == 5 &&
        shortestTrain.totalTimeMinutes == 15 &&
        shortestTrain.legs == 3
    );

    passed &= check(
        "Dijkstra por minutos en tren",
        fastestTrain.found &&
        pathNames(graph, fastestTrain.path) == expectedFastestTrain &&
        fastestTrain.totalDistanceKm == 22 &&
        fastestTrain.totalTimeMinutes == 6 &&
        fastestTrain.legs == 2
    );

    passed &= check(
        "Dijkstra por kilometros en carro",
        shortestCar.found &&
        pathNames(graph, shortestCar.path) == expectedCar &&
        shortestCar.totalDistanceKm == 8 &&
        shortestCar.totalTimeMinutes == 120 &&
        shortestCar.legs == 2
    );

    passed &= check(
        "La eliminacion perezosa descarta entradas viejas",
        shortestTrain.stats.discardedPops > 0
    );

    passed &= check(
        "Los contadores de Dijkstra se registran",
        shortestTrain.stats.pushes > 0 &&
        shortestTrain.stats.pops > 0 &&
        shortestTrain.stats.relaxations > 0
    );

    const DijkstraResult noRoute = dijkstra(
        graph,
        "D",
        "A",
        TransportMode::Train,
        RouteMetric::Kilometers
    );

    passed &= check(
        "No inventa una ruta en sentido contrario",
        !noRoute.found
    );

    bool rejectedUnknownCity = false;

    try {
        dijkstra(
            graph,
            "Atlantis",
            "A",
            TransportMode::Train,
            RouteMetric::Kilometers
        );
    }
    catch (const std::invalid_argument&) {
        rejectedUnknownCity = true;
    }

    passed &= check(
        "Rechaza una ciudad inexistente",
        rejectedUnknownCity
    );

    std::cout << "\nEstadisticas de la ruta mas corta en tren:\n";
    printStats(shortestTrain.stats);

    return passed ? 0 : 1;
}