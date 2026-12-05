#include <iostream>
#include <string>
#include "Graph.h"
#include "GraphM.h"

// Muestra el menú de operaciones para cualquiera de las representaciones.
template <typename GraphType>
void menuGraph(GraphType& graph, const std::string& name) {
    int option = -1;

    while (option != 0) {
        std::cout << "\n--- " << name << " ---\n";
        std::cout << "1. Agregar vertice\n";
        std::cout << "2. Agregar arco\n";
        std::cout << "3. Eliminar vertice\n";
        std::cout << "4. Eliminar arco\n";
        std::cout << "5. Imprimir grafo\n";
        std::cout << "6. Recorrido BFS\n";
        std::cout << "7. Recorrido DFS\n";
        std::cout << "8. Dijkstra Shortest Path\n";
        std::cout << "0. Regresar\n";
        std::cout << "Opcion: ";
        std::cin >> option;

        try {
            if (option == 1) {
                std::string vertex;
                std::cout << "Nombre del vertice (sin espacios): ";
                std::cin >> vertex;

                graph.addVertex(vertex);
                std::cout << "Vertice agregado.\n";
            } else if (option == 2) {
                std::string source;
                std::string target;
                int weight;

                std::cout << "Vertice de origen: ";
                std::cin >> source;
                std::cout << "Vertice de destino: ";
                std::cin >> target;
                std::cout << "Peso del arco: ";
                std::cin >> weight;

                graph.addEdge(source, target, weight);
                std::cout << "Arco agregado.\n";
            } else if (option == 3) {
                std::string vertex;
                std::cout << "Vertice que quieres eliminar: ";
                std::cin >> vertex;

                graph.removeVertex(vertex);
                std::cout << "Vertice eliminado.\n";
            } else if (option == 4) {
                std::string source;
                std::string target;

                std::cout << "Origen del arco: ";
                std::cin >> source;
                std::cout << "Destino del arco: ";
                std::cin >> target;

                graph.removeEdge(source, target);
                std::cout << "Arco eliminado.\n";
            } else if (option == 5) {
                graph.print();
            } else if (option == 6) {
                std::string start;
                std::cout << "Vertice inicial: ";
                std::cin >> start;

                graph.BFS(start);
            } else if (option == 7) {
                std::string start;
                std::cout << "Vertice inicial: ";
                std::cin >> start;

                graph.DFS(start);
            } else if (option == 8) {
                std::string start;
                std::cout << "Vertice inicial: ";
                std::cin >> start;

                graph.Dijkstra(start);
            } else if (option == 0) {
                std::cout << "Regresando al menu principal...\n";
            } else {
                std::cout << "Opcion no valida.\n";
            }
        } catch (const std::exception& error) {
            // Muestra errores como vértices inexistentes o arcos repetidos.
            std::cout << "Error: " << error.what() << std::endl;
        }
    }
}

int main() {
    Graph<std::string> graph;
    GraphM<std::string> graphM;
    int option = -1;

    while (option != 0) {
        std::cout << "\n===== MENU DE GRAFOS =====\n";
        std::cout << "1. Probar Graph (lista de adyacencia)\n";
        std::cout << "2. Probar GraphM (matriz de adyacencia)\n";
        std::cout << "0. Salir\n";
        std::cout << "Opcion: ";
        std::cin >> option;

        if (option == 1) {
            menuGraph(graph, "Graph");
        } else if (option == 2) {
            menuGraph(graphM, "GraphM");
        } else if (option == 0) {
            std::cout << "Fin del programa.\n";
        } else {
            std::cout << "Opcion no valida.\n";
        }
    }

    return 0;
}