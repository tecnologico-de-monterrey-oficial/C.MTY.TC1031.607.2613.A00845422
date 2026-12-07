#ifndef EVIDENCE4_APPLICATION_H
#define EVIDENCE4_APPLICATION_H

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "CitySorting.h"
#include "CsvLoader.h"
#include "Dijkstra.h"
#include "Graph.h"
#include "GraphTraversal.h"

inline int readMenuOption() {
    while (true) {
        std::cout << "Opcion: ";

        std::string line;

        if (!std::getline(std::cin, line)) {
            return 0;
        }

        std::istringstream input(line);
        int option = 0;
        std::string extra;

        if ((input >> option) && !(input >> extra)) {
            return option;
        }

        std::cout << "Entrada invalida. Escribe un numero de opcion.\n";
    }
}

inline std::string readRequiredText(const std::string& prompt) {
    while (true) {
        std::cout << prompt;

        std::string text;

        if (!std::getline(std::cin, text)) {
            throw std::runtime_error("Se cerro la entrada del programa");
        }

        if (text.find_first_not_of(" \t\r\n") == std::string::npos) {
            std::cout << "La respuesta no puede estar vacia.\n";
            continue;
        }

        return text;
    }
}

inline int readExistingCity(
    const Graph& graph,
    const std::string& prompt
) {
    while (true) {
        const std::string cityName = readRequiredText(prompt);
        const int cityIndex = graph.findCity(cityName);

        if (cityIndex != -1) {
            return cityIndex;
        }

        std::cout << "No existe la ciudad \"" << cityName
                  << "\". Intenta de nuevo.\n";
    }
}

inline std::string formatDuration(long long totalMinutes) {
    const long long hours = totalMinutes / 60;
    const long long minutes = totalMinutes % 60;

    std::ostringstream output;
    output << hours << ':'
           << std::setw(2) << std::setfill('0') << minutes;

    return output.str();
}

inline std::string formatTransport(
    const TransportData& transport
) {
    if (!transport.exists) {
        return "-";
    }

    std::ostringstream output;
    output << formatDuration(transport.timeMinutes)
           << ' ' << transport.distanceKm << " km";

    return output.str();
}

inline const GraphEdge* findEdge(
    const Graph& graph,
    int origin,
    int destination
) {
    const std::vector<std::vector<GraphEdge>>& adjacency =
        graph.adjacencyListView();

    for (const GraphEdge& edge : adjacency[origin]) {
        if (edge.destination == destination) {
            return &edge;
        }
    }

    return nullptr;
}

inline void writeOutputFile(
    const std::string& filename,
    const std::string& contents
) {
    const std::string path = "out/" + filename;
    std::ofstream file(path);

    if (!file.is_open()) {
        throw std::runtime_error(
            "No se pudo crear el archivo: " + path
        );
    }

    file << contents;
    file.close();

    if (file.fail()) {
        throw std::runtime_error(
            "Ocurrio un error al escribir: " + path
        );
    }
}

inline void printHashStats(const HashTableStats& stats) {
    std::cout << std::fixed << std::setprecision(3)
              << "Tabla hash: m=" << stats.m
              << ", n=" << stats.n
              << ", alfa=" << stats.loadFactor
              << ", casillas vacias=" << stats.emptyBuckets
              << ", lista mas larga=" << stats.longestList
              << ", rehashes=" << stats.rehashes << '\n';
}

inline std::string unreachableNames(
    const Graph& graph,
    const std::vector<int>& unreachable
) {
    if (unreachable.empty()) {
        return "-";
    }

    std::ostringstream output;

    for (std::size_t index = 0; index < unreachable.size(); index++) {
        if (index > 0) {
            output << ", ";
        }

        output << graph.cities()[unreachable[index]].originalName;
    }

    return output.str();
}

inline std::string traversalFileContents(
    const Graph& graph,
    const TraversalResult& result
) {
    std::ostringstream output;

    for (int cityIndex : result.order) {
        output << graph.cities()[cityIndex].originalName << '\n';
    }

    output << "No alcanzables: "
           << unreachableNames(graph, result.unreachable) << '\n';

    return output.str();
}

inline void printOrderedCities(
    const Graph& graph,
    const CitySortResult& sorted
) {
    for (int cityIndex : sorted.indexes) {
        std::cout << graph.cities()[cityIndex].originalName << '\n';
    }
}

inline int positionOfCity(
    const Graph& graph,
    const std::vector<int>& sortedIndexes,
    const std::string& cityName
) {
    const int cityIndex = graph.findCity(cityName);

    if (cityIndex == -1) {
        return -1;
    }

    for (std::size_t position = 0;
         position < sortedIndexes.size();
         position++) {
        if (sortedIndexes[position] == cityIndex) {
            return static_cast<int>(position + 1);
        }
    }

    return -1;
}

inline void optionAlphabeticalCities(const Graph& graph) {
    std::cout << "\nAntes de ordenar, registra tu prediccion.\n";

    const std::string positionPrediction = readRequiredText(
        "¿En que posiciones crees que quedaran Malaga y Ostersund? "
    );

    const std::string stringPrediction = readRequiredText(
        "¿Que pasaria si se compararan directamente los string? "
    );

    std::cout << "\nTu prediccion de posiciones: "
              << positionPrediction << '\n';
    std::cout << "Tu prediccion sobre comparar string: "
              << stringPrediction << "\n\n";

    const CitySortResult sorted = heapSortCityIndexes(graph);

    std::cout << "Algoritmo: Heap Sort con min-heap propio\n"
              << "Numero de ciudades: " << graph.cityCount() << '\n'
              << "Comparaciones del heap: "
              << sorted.comparisons << "\n\n";

    printOrderedCities(graph, sorted);

    const int malagaPosition =
        positionOfCity(graph, sorted.indexes, "Málaga");
    const int ostersundPosition =
        positionOfCity(graph, sorted.indexes, "Östersund");

    std::cout << "\nPosicion real de Malaga: ";

    if (malagaPosition == -1) {
        std::cout << "no aparece en el grafo\n";
    } else {
        std::cout << malagaPosition << '\n';
    }

    std::cout << "Posicion real de Ostersund: ";

    if (ostersundPosition == -1) {
        std::cout << "no aparece en el grafo\n";
    } else {
        std::cout << ostersundPosition << '\n';
    }

    std::ostringstream output;

    for (int cityIndex : sorted.indexes) {
        output << graph.cities()[cityIndex].originalName << '\n';
    }

    writeOutputFile("output602-1.out", output.str());
    std::cout << "Archivo generado: out/output602-1.out\n";
}

inline void optionAdjacencyList(const Graph& graph) {
    const CitySortResult sortedCities = heapSortCityIndexes(graph);
    std::ostringstream output;

    for (int origin : sortedCities.indexes) {
        const std::vector<int> neighbors =
            alphabeticNeighbors(graph, origin);

        output << graph.cities()[origin].originalName << " -> ";

        if (neighbors.empty()) {
            output << '-';
        }

        bool firstNeighbor = true;

        for (int destination : neighbors) {
            const GraphEdge* edge =
                findEdge(graph, origin, destination);

            if (edge == nullptr) {
                continue;
            }

            if (!firstNeighbor) {
                output << ", ";
            }

            output << graph.cities()[destination].originalName
                   << " (tren " << formatTransport(edge->train)
                   << " | carro " << formatTransport(edge->car)
                   << ')';

            firstNeighbor = false;
        }

        output << '\n';
    }

    writeOutputFile("output602-2.out", output.str());

    std::cout << "\nLista de adyacencias:\n"
              << output.str()
              << "Archivo generado: out/output602-2.out\n\n";

    printHashStats(graph.hashStats());
}

inline void printBfsResult(
    const Graph& graph,
    const TraversalResult& result
) {
    std::cout << "BFS:\n";

    for (int cityIndex : result.order) {
        std::cout << "  " << graph.cities()[cityIndex].originalName
                  << " (nivel " << result.levels[cityIndex] << ")\n";
    }

    std::cout << "No alcanzables: "
              << unreachableNames(graph, result.unreachable) << '\n';
}

inline void printDfsResult(
    const Graph& graph,
    const TraversalResult& result
) {
    std::cout << "DFS en preorden:\n";

    for (std::size_t position = 0;
         position < result.order.size();
         position++) {
        std::cout << "  " << position + 1 << ". "
                  << graph.cities()[result.order[position]].originalName
                  << '\n';
    }

    std::cout << "No alcanzables: "
              << unreachableNames(graph, result.unreachable) << '\n';
}

inline void optionTraversals(const Graph& graph) {
    const int startIndex = readExistingCity(
        graph,
        "Ciudad inicial: "
    );
    const std::string& startName =
        graph.cities()[startIndex].originalName;

    const TraversalResult bfs =
        breadthFirstSearch(graph, startName);
    const TraversalResult dfs =
        depthFirstSearch(graph, startName);

    std::cout << "\nRecorridos desde "
              << startName << ":\n";
    printBfsResult(graph, bfs);
    std::cout << '\n';
    printDfsResult(graph, dfs);

    writeOutputFile(
        "output602-3.out",
        traversalFileContents(graph, bfs)
    );

    writeOutputFile(
        "output602-4.out",
        traversalFileContents(graph, dfs)
    );

    std::cout << "\nArchivos generados:\n"
              << "  out/output602-3.out\n"
              << "  out/output602-4.out\n"
              << "Ultima ciudad recorrida: " << startName << '\n';
}

inline void printDijkstraStats(const DijkstraStats& stats) {
    std::cout << "  Push: " << stats.pushes << '\n'
              << "  Pop: " << stats.pops << '\n'
              << "  Pop descartados: "
              << stats.discardedPops << '\n'
              << "  Relajaciones: "
              << stats.relaxations << '\n';
}

inline const char* transportModeName(TransportMode mode) {
    return mode == TransportMode::Train ? "tren" : "carro";
}

inline void printDijkstraResult(
    const Graph& graph,
    const DijkstraResult& result,
    const std::string& label,
    TransportMode mode,
    const std::string& originName,
    const std::string& destinationName
) {
    std::cout << "\n" << label << ":\n";

    if (!result.found) {
        std::cout << "No hay ruta en "
                  << transportModeName(mode)
                  << " de " << originName
                  << " a " << destinationName << ".\n";
        printDijkstraStats(result.stats);
        return;
    }

    std::cout << "  Ruta: ";

    for (std::size_t position = 0;
         position < result.path.size();
         position++) {
        if (position > 0) {
            std::cout << " -> ";
        }

        std::cout << graph.cities()[result.path[position]].originalName;
    }

    std::cout << "\n  Distancia total: "
              << result.totalDistanceKm << " km"
              << "\n  Tiempo total: "
              << formatDuration(result.totalTimeMinutes)
              << "\n  Tramos: " << result.legs << '\n';

    printDijkstraStats(result.stats);
}

inline bool samePath(
    const DijkstraResult& first,
    const DijkstraResult& second
) {
    return first.found &&
           second.found &&
           first.path == second.path;
}

inline void printPathComparison(
    const char* modeName,
    const DijkstraResult& shortest,
    const DijkstraResult& fastest
) {
    std::cout << "\nEn " << modeName << ", la ruta mas corta y la "
              << "mas rapida ";

    if (!shortest.found || !fastest.found) {
        std::cout << "no se pueden comparar porque no existe alguna ruta.\n";
    } else if (samePath(shortest, fastest)) {
        std::cout << "son la misma.\n";
    } else {
        std::cout << "son diferentes.\n";
    }
}

inline void printFasterTransport(
    const DijkstraResult& fastestTrain,
    const DijkstraResult& fastestCar
) {
    std::cout << "\nComparacion de la ruta mas rapida por tiempo:\n";

    if (!fastestTrain.found && !fastestCar.found) {
        std::cout << "No hay ruta disponible en tren ni en carro.\n";
    } else if (!fastestTrain.found) {
        std::cout << "Solo existe una ruta en carro.\n";
    } else if (!fastestCar.found) {
        std::cout << "Solo existe una ruta en tren.\n";
    } else if (fastestTrain.totalTimeMinutes <
               fastestCar.totalTimeMinutes) {
        std::cout << "El tren tarda menos tiempo.\n";
    } else if (fastestCar.totalTimeMinutes <
               fastestTrain.totalTimeMinutes) {
        std::cout << "El carro tarda menos tiempo.\n";
    } else {
        std::cout << "Tren y carro tardan lo mismo.\n";
    }
}

inline void optionRoutes(const Graph& graph) {
    const int originIndex = readExistingCity(
        graph,
        "Ciudad de origen: "
    );

    int destinationIndex = -1;

    while (destinationIndex == -1) {
        destinationIndex = readExistingCity(
            graph,
            "Ciudad de destino: "
        );

        if (destinationIndex == originIndex) {
            std::cout << "El origen y el destino deben ser distintos.\n";
            destinationIndex = -1;
        }
    }

    const std::string& originName =
        graph.cities()[originIndex].originalName;
    const std::string& destinationName =
        graph.cities()[destinationIndex].originalName;

    const std::string routePrediction = readRequiredText(
        "Predice: ¿la ruta mas corta y la mas rapida seran iguales? "
    );

    const std::string transportPrediction = readRequiredText(
        "Predice: ¿sera mas rapido el tren o el carro? "
    );

    std::cout << "\nTus predicciones:\n"
              << "  Rutas iguales: " << routePrediction << '\n'
              << "  Medio mas rapido: " << transportPrediction << '\n';

    const DijkstraResult shortestTrain = dijkstra(
        graph,
        originName,
        destinationName,
        TransportMode::Train,
        RouteMetric::Kilometers
    );

    const DijkstraResult fastestTrain = dijkstra(
        graph,
        originName,
        destinationName,
        TransportMode::Train,
        RouteMetric::Minutes
    );

    const DijkstraResult shortestCar = dijkstra(
        graph,
        originName,
        destinationName,
        TransportMode::Car,
        RouteMetric::Kilometers
    );

    const DijkstraResult fastestCar = dijkstra(
        graph,
        originName,
        destinationName,
        TransportMode::Car,
        RouteMetric::Minutes
    );

    printDijkstraResult(
        graph,
        shortestTrain,
        "Tren - mas corta (km)",
        TransportMode::Train,
        originName,
        destinationName
    );

    printDijkstraResult(
        graph,
        fastestTrain,
        "Tren - mas rapida (tiempo)",
        TransportMode::Train,
        originName,
        destinationName
    );

    printDijkstraResult(
        graph,
        shortestCar,
        "Carro - mas corta (km)",
        TransportMode::Car,
        originName,
        destinationName
    );

    printDijkstraResult(
        graph,
        fastestCar,
        "Carro - mas rapida (tiempo)",
        TransportMode::Car,
        originName,
        destinationName
    );

    printPathComparison("tren", shortestTrain, fastestTrain);
    printPathComparison("carro", shortestCar, fastestCar);
    printFasterTransport(fastestTrain, fastestCar);
}

inline void printExperimentStats(
    const char* label,
    const HashTableStats& stats
) {
    std::cout << "\n" << label << '\n'
              << "  m final: " << stats.m << '\n'
              << "  alfa: " << std::fixed << std::setprecision(3)
              << stats.loadFactor << '\n'
              << "  casillas vacias: " << stats.emptyBuckets << '\n'
              << "  lista mas larga: " << stats.longestList << '\n'
              << "  rehashes: " << stats.rehashes << '\n'
              << "  comparaciones promedio en busqueda exitosa: "
              << stats.averageSuccessfulSearch << '\n';
}

inline void optionHashExperiment(const Graph& graph) {
    const std::string prediction = readRequiredText(
        "Predice la lista mas larga con cada funcion hash: "
    );

    std::cout << "Tu prediccion: " << prediction << "\n";

    CityHashTable polynomial(
        11,
        CityHashMode::PolynomialBase31
    );

    CityHashTable firstCharacter(
        11,
        CityHashMode::FirstCharacter
    );

    for (int index = 0; index < graph.cityCount(); index++) {
        const std::string& cityName =
            graph.cities()[index].originalName;

        polynomial.insert(cityName, index);
        firstCharacter.insert(cityName, index);
    }

    printExperimentStats(
        "Hash polinomial base 31:",
        polynomial.stats()
    );

    printExperimentStats(
        "Hash del primer caracter:",
        firstCharacter.stats()
    );
}

inline void printLoadSummary(
    const LoadResult& loaded,
    const Graph& graph
) {
    std::cout << "Renglones de datos leidos: "
              << loaded.rowsRead << '\n'
              << "Renglones validos: "
              << loaded.routes.size() << '\n'
              << "Renglones descartados: "
              << loaded.discarded.size() << '\n'
              << "Ciudades: " << graph.cityCount() << '\n';

    printHashStats(graph.hashStats());

    if (!loaded.discarded.empty()) {
        std::cout << "\nRenglones descartados:\n";

        for (const DiscardedLine& discarded : loaded.discarded) {
            std::cout << "  Linea " << discarded.lineNumber
                      << ": " << discarded.reason << '\n';
        }
    }

    std::cout << '\n';
}

inline void runApplication(
    const LoadResult& loaded,
    const Graph& graph
) {
    printLoadSummary(loaded, graph);

    while (true) {
        std::cout << "===== RUTAS ENTRE CIUDADES =====\n"
                  << "1. Ciudades en orden alfabetico\n"
                  << "2. Lista de adyacencias\n"
                  << "3. Recorridos BFS y DFS\n"
                  << "4. Rutas entre dos ciudades\n"
                  << "5. Experimento de funcion hash\n"
                  << "0. Salir\n";

        const int option = readMenuOption();

        try {
            if (option == 1) {
                optionAlphabeticalCities(graph);
            } else if (option == 2) {
                optionAdjacencyList(graph);
            } else if (option == 3) {
                optionTraversals(graph);
            } else if (option == 4) {
                optionRoutes(graph);
            } else if (option == 5) {
                optionHashExperiment(graph);
            } else if (option == 0) {
                std::cout << "Fin del programa.\n";
                return;
            } else {
                std::cout << "Opcion no valida.\n";
            }
        }
        catch (const std::exception& error) {
            std::cout << "Error: " << error.what() << '\n';
        }

        std::cout << '\n';
    }
}

#endif