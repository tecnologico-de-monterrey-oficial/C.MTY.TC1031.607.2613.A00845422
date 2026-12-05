#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <iostream>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>
#include "Edge.h"

// Grafo representado mediante listas de adyacencia.
template <typename T>
class Graph {
private:
    std::vector<T> vertices;
    std::vector<std::vector<Edge<T>>> adjList;

    // Busca un vértice y devuelve su índice; si no existe, devuelve -1.
    int findVertex(const T& vertex) const {
        auto it = std::find(vertices.begin(), vertices.end(), vertex);

        if (it == vertices.end()) {
            return -1;
        }

        return static_cast<int>(it - vertices.begin());
    }

    // Función auxiliar recursiva para recorrer el grafo en profundidad.
    void DFSVisit(int index, std::vector<bool>& visited) const {
        visited[index] = true;
        std::cout << vertices[index] << " ";

        for (const Edge<T>& edge : adjList[index]) {
            int neighbor = findVertex(edge.target);

            if (!visited[neighbor]) {
                DFSVisit(neighbor, visited);
            }
        }
    }

public:
    Graph() = default;

    // Construye un grafo a partir de una lista de vértices y arcos.
    Graph(const std::vector<T>& vertexList, const std::vector<Edge<T>>& edgeList) {
        for (const T& vertex : vertexList) {
            addVertex(vertex);
        }

        for (const Edge<T>& edge : edgeList) {
            addEdge(edge);
        }
    }

    // Agrega un vértice si todavía no existe.
    void addVertex(const T& vertex) {
        if (findVertex(vertex) != -1) {
            throw std::invalid_argument("El vertice ya existe");
        }

        vertices.push_back(vertex);
        adjList.push_back(std::vector<Edge<T>>());
    }

    // Agrega un arco dirigido.
    void addEdge(const Edge<T>& edge) {
        int sourceIndex = findVertex(edge.source);
        int targetIndex = findVertex(edge.target);

        if (sourceIndex == -1 || targetIndex == -1) {
            throw std::invalid_argument("La fuente o el destino no existen");
        }

        // Evita repetir un arco con el mismo origen y destino.
        for (const Edge<T>& current : adjList[sourceIndex]) {
            if (current.target == edge.target) {
                throw std::invalid_argument("El arco ya existe");
            }
        }

        adjList[sourceIndex].push_back(edge);
    }

    // Permite agregar un arco indicando sus partes por separado.
    void addEdge(const T& source, const T& target, int weight) {
        addEdge(Edge<T>(source, target, weight));
    }

    // Elimina el vértice y todos los arcos que llegan a él o salen de él.
    void removeVertex(const T& vertex) {
        int index = findVertex(vertex);

        if (index == -1) {
            throw std::invalid_argument("El vertice no existe");
        }

        vertices.erase(vertices.begin() + index);
        adjList.erase(adjList.begin() + index);

        // Quita de las listas los arcos que apuntaban al vértice eliminado.
        for (std::vector<Edge<T>>& edges : adjList) {
            edges.erase(
                std::remove_if(
                    edges.begin(),
                    edges.end(),
                    [&vertex](const Edge<T>& edge) {
                        return edge.target == vertex;
                    }
                ),
                edges.end()
            );
        }
    }

    // Elimina el arco dirigido desde source hasta target.
    void removeEdge(const T& source, const T& target) {
        int sourceIndex = findVertex(source);

        if (sourceIndex == -1 || findVertex(target) == -1) {
            throw std::invalid_argument("La fuente o el destino no existen");
        }

        std::vector<Edge<T>>& edges = adjList[sourceIndex];

        auto it = std::find_if(
            edges.begin(),
            edges.end(),
            [&target](const Edge<T>& edge) {
                return edge.target == target;
            }
        );

        if (it == edges.end()) {
            throw std::invalid_argument("El arco no existe");
        }

        edges.erase(it);
    }

    // Imprime cada vértice y sus arcos de salida.
    void print() const {
        std::cout << "Grafo con listas de adyacencia:\n";

        for (int i = 0; i < static_cast<int>(vertices.size()); i++) {
            std::cout << vertices[i] << ": ";

            for (int j = 0; j < static_cast<int>(adjList[i].size()); j++) {
                std::cout << adjList[i][j].target
                          << " (peso " << adjList[i][j].weight << ")";

                if (j < static_cast<int>(adjList[i].size()) - 1) {
                    std::cout << ", ";
                }
            }

            std::cout << std::endl;
        }
    }

    // Recorre e imprime los vértices alcanzables en anchura.
    void BFS(const T& start) const {
        int startIndex = findVertex(start);

        if (startIndex == -1) {
            throw std::invalid_argument("El vertice inicial no existe");
        }

        std::vector<bool> visited(vertices.size(), false);
        std::queue<int> pending;

        visited[startIndex] = true;
        pending.push(startIndex);

        std::cout << "BFS: ";

        while (!pending.empty()) {
            int current = pending.front();
            pending.pop();

            std::cout << vertices[current] << " ";

            for (const Edge<T>& edge : adjList[current]) {
                int neighbor = findVertex(edge.target);

                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    pending.push(neighbor);
                }
            }
        }

        std::cout << std::endl;
    }

    // Recorre e imprime los vértices alcanzables en profundidad.
    void DFS(const T& start) const {
        int startIndex = findVertex(start);

        if (startIndex == -1) {
            throw std::invalid_argument("El vertice inicial no existe");
        }

        std::vector<bool> visited(vertices.size(), false);

        std::cout << "DFS: ";
        DFSVisit(startIndex, visited);
        std::cout << std::endl;
    }

    // Calcula e imprime los caminos mínimos desde el vértice inicial.
    void Dijkstra(const T& start) const {
        int startIndex = findVertex(start);

        if (startIndex == -1) {
            throw std::invalid_argument("El vertice inicial no existe");
        }

        int count = static_cast<int>(vertices.size());
        const long long infinity = std::numeric_limits<long long>::max();

        std::vector<long long> distance(count, infinity);
        std::vector<int> previous(count, -1);
        std::vector<bool> visited(count, false);

        // Dijkstra requiere que todos los pesos sean no negativos.
        for (const std::vector<Edge<T>>& edges : adjList) {
            for (const Edge<T>& edge : edges) {
                if (edge.weight < 0) {
                    throw std::invalid_argument(
                        "Dijkstra no permite pesos negativos"
                    );
                }
            }
        }

        distance[startIndex] = 0;

        // En cada vuelta se elige el vértice no visitado más cercano.
        for (int step = 0; step < count; step++) {
            int current = -1;

            for (int i = 0; i < count; i++) {
                if (!visited[i] &&
                    (current == -1 || distance[i] < distance[current])) {
                    current = i;
                }
            }

            if (current == -1 || distance[current] == infinity) {
                break;
            }

            visited[current] = true;

            for (const Edge<T>& edge : adjList[current]) {
                int neighbor = findVertex(edge.target);
                long long newDistance = distance[current] + edge.weight;

                if (newDistance < distance[neighbor]) {
                    distance[neighbor] = newDistance;
                    previous[neighbor] = current;
                }
            }
        }

        // Reconstruye e imprime el camino a cada vértice.
        std::cout << "Caminos minimos desde " << start << ":\n";

        for (int destination = 0; destination < count; destination++) {
            std::cout << start << " -> " << vertices[destination] << ": ";

            if (distance[destination] == infinity) {
                std::cout << "no hay camino\n";
                continue;
            }

            std::vector<int> path;
            int current = destination;

            while (current != -1) {
                path.push_back(current);
                current = previous[current];
            }

            for (int i = static_cast<int>(path.size()) - 1; i >= 0; i--) {
                std::cout << vertices[path[i]];

                if (i > 0) {
                    std::cout << " -> ";
                }
            }

            std::cout << " | distancia: " << distance[destination] << "\n";
        }
    }
};

#endif