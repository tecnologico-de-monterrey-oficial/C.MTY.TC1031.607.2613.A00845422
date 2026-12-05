#ifndef Heap_h
#define Heap_h

#include <iostream>
#include <stdexcept>
#include <vector>

// Esta clase funciona como un MaxHeap: el valor mayor tiene prioridad.
template <typename T>
class Heap {
private:
    std::vector<T> heap;

    // Intercambia dos elementos de la lista.
    void swap(int a, int b);

    // Restaura la propiedad del heap desde un padre hacia abajo.
    void shiftDown(int index);

public:
    Heap() = default;
    Heap(const std::vector<T>& list);

    // Operaciones de la fila priorizada.
    void push(T data);
    T pop();
    T top() const;
    bool empty() const;
    int size() const;

    // Métodos para mostrar el contenido del heap.
    void print() const;
    void printTree(int index, int space) const;
};

// Construye el heap a partir de una lista.
template <typename T>
Heap<T>::Heap(const std::vector<T>& list) : heap(list) {
    // Se comienza desde el último padre y se avanza hacia la raíz.
    int lastParent = static_cast<int>(heap.size() / 2) - 1;

    for (int parent = lastParent; parent >= 0; parent--) {
        shiftDown(parent);
    }
}

// Intercambia dos valores del heap.
template <typename T>
void Heap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

// Mueve un valor hacia abajo hasta restaurar la propiedad de MaxHeap.
template <typename T>
void Heap<T>::shiftDown(int index) {
    int lastParent = static_cast<int>(heap.size() / 2) - 1;

    while (index <= lastParent) {
        int firstChild = index * 2 + 1;
        int largestChild = firstChild;
        int secondChild = index * 2 + 2;

        // Si existen dos hijos, selecciona el de mayor valor.
        if (secondChild < static_cast<int>(heap.size()) &&
            heap[secondChild] > heap[firstChild]) {
            largestChild = secondChild;
        }

        // Si el hijo es mayor, se intercambia con el padre.
        if (heap[largestChild] > heap[index]) {
            swap(index, largestChild);
            index = largestChild;
        } else {
            break;
        }
    }
}

// Agrega un dato y lo mueve hacia arriba si tiene mayor prioridad.
template <typename T>
void Heap<T>::push(T data) {
    heap.push_back(data);
    int index = static_cast<int>(heap.size()) - 1;

    while (index > 0) {
        int father = (index - 1) / 2;

        if (heap[index] > heap[father]) {
            swap(index, father);
            index = father;
        } else {
            break;
        }
    }
}

// Elimina y regresa el valor de mayor prioridad.
template <typename T>
T Heap<T>::pop() {
    if (empty()) {
        throw std::out_of_range("El MaxHeap esta vacio");
    }

    T data = heap[0];

    // Si solo queda un elemento, se elimina directamente.
    if (heap.size() == 1) {
        heap.pop_back();
        return data;
    }

    // La última posición ocupa la raíz y luego se restaura el heap.
    heap[0] = heap.back();
    heap.pop_back();
    shiftDown(0);

    return data;
}

// Consulta el valor de mayor prioridad sin eliminarlo.
template <typename T>
T Heap<T>::top() const {
    if (empty()) {
        throw std::out_of_range("El MaxHeap esta vacio");
    }

    return heap[0];
}

// Indica si el heap no contiene elementos.
template <typename T>
bool Heap<T>::empty() const {
    return heap.empty();
}

// Regresa la cantidad de elementos.
template <typename T>
int Heap<T>::size() const {
    return static_cast<int>(heap.size());
}

// Imprime los elementos en el orden interno del heap.
template <typename T>
void Heap<T>::print() const {
    for (const T& data : heap) {
        std::cout << data << " ";
    }
    std::cout << std::endl;
}

// Imprime la estructura del heap como árbol.
template <typename T>
void Heap<T>::printTree(int index, int space) const {
    if (index >= static_cast<int>(heap.size())) {
        return;
    }

    space += 5;

    // Primero se imprime el hijo derecho para orientar el árbol.
    printTree(2 * index + 2, space);

    std::cout << std::endl;
    for (int i = 5; i < space; i++) {
        std::cout << " ";
    }
    std::cout << heap[index] << std::endl;

    // Después se imprime el hijo izquierdo.
    printTree(2 * index + 1, space);
}

#endif