#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "Graph.h"
#include "GraphTraversal.h"

Route makeRoute(
    const std::string& origin,
    const std::string& destination,
    bool hasTrain,
    bool hasCar
) {
    Route route;
    route.origin = origin;
    route.destination = destination;

    route.train.exists = hasTrain;
    route.train.timeMinutes = hasTrain ? 60 : 0;
    route.train.distanceKm = hasTrain ? 100 : 0;

    route.car.exists = hasCar;
    route.car.timeMinutes = hasCar ? 90 : 0;
    route.car.distanceKm = hasCar ? 110 : 0;

    return route;
}

bool check(const char* name, bool condition) {
    std::cout << name << " | "
              << (condition ? "OK" : "FALLO") << '\n';

    return condition;
}

void printBfs(
    const Graph& graph,
    const TraversalResult& result
) {
    std::cout << "\nBFS con niveles: ";

    for (std::size_t i = 0; i < result.order.size(); i++) {
        const int cityIndex = result.order[i];

        if (i > 0) {
            std::cout << ", ";
        }

        std::cout << graph.cities()[cityIndex].originalName
                  << " (nivel " << result.levels[cityIndex] << ")";
    }

    std::cout << '\n';
}

void printOrder(
    const char* label,
    const Graph& graph,
    const std::vector<int>& order
) {
    std::cout << label;

    for (std::size_t i = 0; i < order.size(); i++) {
        if (i > 0) {
            std::cout << ", ";
        }

        std::cout << graph.cities()[order[i]].originalName;
    }

    std::cout << '\n';
}

void printUnreachable(
    const Graph& graph,
    const std::vector<int>& unreachable
) {
    std::cout << "No alcanzables: ";

    if (unreachable.empty()) {
        std::cout << '-';
    }

    for (std::size_t i = 0; i < unreachable.size(); i++) {
        if (i > 0) {
            std::cout << ", ";
        }

        std::cout << graph.cities()[unreachable[i]].originalName;
    }

    std::cout << '\n';
}

int main() {
    const std::vector<Route> routes = {
        makeRoute("A", "C", true, false),
        makeRoute("A", "B", false, true),
        makeRoute("B", "C", false, true),
        makeRoute("C", "B", true, false),
        makeRoute("D", "E", false, true)
    };

    const Graph graph(routes);
    bool passed = true;

    const TraversalResult bfs =
        breadthFirstSearch(graph, "a");
    const TraversalResult dfs =
        depthFirstSearch(graph, "A");

    const std::vector<int> expectedOrder = {
        graph.findCity("A"),
        graph.findCity("B"),
        graph.findCity("C")
    };

    const std::vector<int> expectedUnreachable = {
        graph.findCity("D"),
        graph.findCity("E")
    };

    passed &= check(
        "BFS visita vecinos en orden alfabetico",
        bfs.order == expectedOrder
    );

    passed &= check(
        "Niveles BFS correctos",
        bfs.levels[graph.findCity("A")] == 0 &&
        bfs.levels[graph.findCity("B")] == 1 &&
        bfs.levels[graph.findCity("C")] == 1 &&
        bfs.levels[graph.findCity("D")] == -1 &&
        bfs.levels[graph.findCity("E")] == -1
    );

    passed &= check(
        "DFS recursivo en preorden",
        dfs.order == expectedOrder
    );

    passed &= check(
        "Ciudades no alcanzables ordenadas",
        bfs.unreachable == expectedUnreachable &&
        dfs.unreachable == expectedUnreachable
    );

    printBfs(graph, bfs);
    printOrder("DFS en preorden: ", graph, dfs.order);
    printUnreachable(graph, bfs.unreachable);

    bool bfsRejectedUnknownCity = false;

    try {
        breadthFirstSearch(graph, "Atlantis");
    }
    catch (const std::invalid_argument&) {
        bfsRejectedUnknownCity = true;
    }

    passed &= check(
        "BFS rechaza ciudad inexistente",
        bfsRejectedUnknownCity
    );

    bool dfsRejectedUnknownCity = false;

    try {
        depthFirstSearch(graph, "Atlantis");
    }
    catch (const std::invalid_argument&) {
        dfsRejectedUnknownCity = true;
    }

    passed &= check(
        "DFS rechaza ciudad inexistente",
        dfsRejectedUnknownCity
    );

    return passed ? 0 : 1;
}