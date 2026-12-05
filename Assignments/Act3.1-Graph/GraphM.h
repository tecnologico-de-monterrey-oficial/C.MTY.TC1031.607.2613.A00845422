#ifndef GraphM_h
#define GraphM_h

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

// Grafo representado mediante matriz de adyacencia.
template <typename T>
class GraphM {
private:
    std::vector<T> vertices;

    // weights guarda el peso de los arcos.
    std::vector<std::vector<int>> weights;

    // edgeExists distingue entre un arco de peso cero y un arco inexistente.
    std::vector<std::vector<bool>> edgeExists;

    // Busca un vértice y devuelve su índice; si no existe, devuelve -1.
    int findVertex(const T& vertex) const {
        auto it = std::find(vertices.begin(), vertices.end(), vertex);

        if (it == vertices.end()) {
            return -1;
        }

        return static_cast<int>(it - vertices.begin());
    }

    // Función auxiliar recursiva para el recorrido DFS.
    void DFSVisit(int index, std::vector<bool>& visited) const {
        visited[index] = true;
        std::cout << vertices[index] << " ";

        for (int neighbor = 0;
             neighbor < static_cast<int>(vertices.size());
             neighbor++) {
            if (edgeExists[index][neighbor] && !visited[neighbor]) {
                DFSVisit(neighbor, visited);
            }
        }
    }

public:
    GraphM() = default;

    // Construye un grafo a partir de una lista de vértices y arcos.
    GraphM(const std::vector<T>& vertexList,
           const std::vector<Edge<T>>& edgeList) {
        for (const T& vertex : vertexList) {
            addVertex(vertex);
        }

        for (const Edge<T>& edge : edgeList) {
            addEdge(edge);
        }
    }

    // Agrega un vértice y amplía la matriz.
    void addVertex(const T& vertex) {
        if (findVertex(vertex) != -1) {
            throw std::invalid_argument("El vertice ya existe");
        }

        vertices.push_back(vertex);

        // Agrega una nueva columna a cada fila existente.
        for (std::vector<int>& row : weights) {
            row.push_back(0);
        }

        for (std::vector<bool>& row : edgeExists) {
            row.push_back(false);
        }

        // Agrega una nueva fila para el vértice.
        weights.push_back(std::vector<int>(vertices.size(), 0));
        edgeExists.push_back(std::vector<bool>(vertices.size(), false));
    }

    // Agrega un arco dirigido y guarda su peso en la matriz.
    void addEdge(const Edge<T>& edge) {
        int sourceIndex = findVertex(edge.source);
        int targetIndex = findVertex(edge.target);

        if (sourceIndex == -1 || targetIndex == -1) {
            throw std::invalid_argument("La fuente o el destino no existen");
        }

        if (edgeExists[sourceIndex][targetIndex]) {
            throw std::invalid_argument("El arco ya existe");
        }

        weights[sourceIndex][targetIndex] = edge.weight;
        edgeExists[sourceIndex][targetIndex] = true;
    }

    // Permite agregar un arco indicando sus partes por separado.
    void addEdge(const T& source, const T& target, int weight) {
        addEdge(Edge<T>(source, target, weight));
    }

    // Elimina el vértice y su fila y columna correspondientes.
    void removeVertex(const T& vertex) {
        int index = findVertex(vertex);

        if (index == -1) {
            throw std::invalid_argument("El vertice no existe");
        }

        vertices.erase(vertices.begin() + index);
        weights.erase(weights.begin() + index);
        edgeExists.erase(edgeExists.begin() + index);

        // Elimina la columna del vértice en cada fila restante.
        for (std::vector<int>& row : weights) {
            row.erase(row.begin() + index);
        }

        for (std::vector<bool>& row : edgeExists) {
            row.erase(row.begin() + index);
        }
    }

    // Elimina el arco dirigido desde source hasta target.
    void removeEdge(const T& source, const T& target) {
        int sourceIndex = findVertex(source);
        int targetIndex = findVertex(target);

        if (sourceIndex == -1 || targetIndex == -1) {
            throw std::invalid_argument("La fuente o el destino no existen");
        }

        if (!edgeExists[sourceIndex][targetIndex]) {
            throw std::invalid_argument("El arco no existe");
        }

        edgeExists[sourceIndex][targetIndex] = false;
        weights[sourceIndex][targetIndex] = 0;
    }

    // Imprime la matriz de adyacencia con sus pesos.
    void print() const {
        std::cout << "Grafo con matriz de adyacencia:\n\t";

        for (const T& vertex : vertices) {
            std::cout << vertex << "\t";
        }

        std::cout << std::endl;

        for (int row = 0; row < static_cast<int>(vertices.size()); row++) {
            std::cout << vertices[row] << "\t";

            for (int column = 0;
                 column < static_cast<int>(vertices.size());
                 column++) {
                if (edgeExists[row][column]) {
                    std::cout << weights[row][column];
                } else {
                    std::cout << "-";
                }

                std::cout << "\t";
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
        std::vector<int> pending;

        visited[startIndex] = true;
        pending.push_back(startIndex);

        std::cout << "BFS: ";

        while (!pending.empty()) {
            int current = pending.front();
            pending.erase(pending.begin());

            std::cout << vertices[current] << " ";

            for (int neighbor = 0;
                 neighbor < static_cast<int>(vertices.size());
                 neighbor++) {
                if (edgeExists[current][neighbor] && !visited[neighbor]) {
                    visited[neighbor] = true;
                    pending.push_back(neighbor);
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
        for (int i = 0; i < count; i++) {
            for (int j = 0; j < count; j++) {
                if (edgeExists[i][j] && weights[i][j] < 0) {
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

            for (int neighbor = 0; neighbor < count; neighbor++) {
                if (!edgeExists[current][neighbor]) {
                    continue;
                }

                long long newDistance =
                    distance[current] + weights[current][neighbor];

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