#ifndef Edge_h
#define Edge_h

// Representa un arco dirigido entre dos vértices, con un peso.
template <typename T>
struct Edge {
    T source;
    T target;
    int weight;

    Edge(const T& source, const T& target, int weight)
        : source(source), target(target), weight(weight) {}
};

#endif