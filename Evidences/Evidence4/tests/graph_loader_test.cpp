#include <exception>
#include <iostream>
#include <string>

#include "CsvLoader.h"
#include "Graph.h"

int main(int argc, char* argv[]) {
    const std::string filename =
        argc > 1 ? argv[1] : "data/EuropeCities2026.csv";

    try {
        const LoadResult loaded = loadRoutes(filename);
        const Graph graph(loaded.routes);
        const HashTableStats stats = graph.hashStats();

        std::cout << "Archivo: " << filename << '\n';
        std::cout << "Renglones de datos leidos: "
                  << loaded.rowsRead << '\n';
        std::cout << "Renglones validos: "
                  << loaded.routes.size() << '\n';
        std::cout << "Renglones descartados: "
                  << loaded.discarded.size() << '\n';
        std::cout << "Ciudades: " << graph.cityCount() << '\n';
        std::cout << "Conexiones dirigidas: "
                  << graph.routeCount() << "\n\n";

        std::cout << "Reporte de renglones descartados:\n";

        for (const DiscardedLine& discarded : loaded.discarded) {
            std::cout << "  Linea " << discarded.lineNumber
                      << ": " << discarded.reason << '\n';
        }

        std::cout << "\nEstadisticas de la tabla hash:\n"
                  << "  m: " << stats.m << '\n'
                  << "  n: " << stats.n << '\n'
                  << "  alfa: " << stats.loadFactor << '\n'
                  << "  casillas vacias: "
                  << stats.emptyBuckets << '\n'
                  << "  lista mas larga: "
                  << stats.longestList << '\n'
                  << "  rehashes: " << stats.rehashes << '\n';

        if (graph.findCity("MALAGA") !=
            graph.findCity("Málaga")) {
            std::cerr << "\nLa busqueda normalizada de Malaga fallo.\n";
            return 1;
        }

        std::cout << "\nBusqueda de Malaga con y sin acento: OK\n";
    }
    catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}