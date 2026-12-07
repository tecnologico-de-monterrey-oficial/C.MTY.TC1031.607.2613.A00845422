#include <exception>
#include <iostream>

#include "Application.h"
#include "CsvLoader.h"
#include "Graph.h"

int main() {
    try {
        const LoadResult loaded =
            loadRoutes("data/EuropeCities2026.csv");
        const Graph graph(loaded.routes);

        runApplication(loaded, graph);
    }
    catch (const std::exception& error) {
        std::cerr << "Error al iniciar la aplicacion: "
                  << error.what() << '\n';
        return 1;
    }

    return 0;
}