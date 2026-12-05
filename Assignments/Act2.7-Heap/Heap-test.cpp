#include <iostream>
#include <vector>
#include "Heap.h"
#include "MinHeap.h"

// Ordena la lista usando un MaxHeap para ascendente
// y un MinHeap para descendente.
std::vector<int> heapSort(const std::vector<int>& list, bool ascending) {
    std::vector<int> result;
    result.reserve(list.size());

    if (ascending) {
        // El MaxHeap entrega los valores del mayor al menor.
        // Se guardan desde el final para que el resultado sea ascendente.
        Heap<int> heap(list);

        while (!heap.empty()) {
            result.push_back(heap.pop());
        }

        // Invierte el resultado para dejarlo en orden ascendente.
        for (int left = 0, right = static_cast<int>(result.size()) - 1;
             left < right; left++, right--) {
            int temp = result[left];
            result[left] = result[right];
            result[right] = temp;
        }
    } else {
        // El MinHeap entrega primero los valores menores.
        // Se invierte al final para obtener el orden descendente.
        MinHeap<int> heap(list);

        while (!heap.empty()) {
            result.push_back(heap.pop());
        }

        for (int left = 0, right = static_cast<int>(result.size()) - 1;
             left < right; left++, right--) {
            int temp = result[left];
            result[left] = result[right];
            result[right] = temp;
        }
    }

    return result;
}

// Muestra un menú de operaciones para el heap seleccionado.
template <typename TipoHeap>
void menuHeap(TipoHeap& heap, const std::string& nombre) {
    int opcion = -1;

    while (opcion != 0) {
        std::cout << "\n--- " << nombre << " ---\n";
        std::cout << "1. Insertar valor (push)\n";
        std::cout << "2. Eliminar el tope (pop)\n";
        std::cout << "3. Consultar el tope (top)\n";
        std::cout << "4. Verificar si esta vacio (empty)\n";
        std::cout << "5. Obtener el tamano (size)\n";
        std::cout << "6. Mostrar elementos\n";
        std::cout << "0. Regresar al menu principal\n";
        std::cout << "Opcion: ";
        std::cin >> opcion;

        switch (opcion) {
            case 1: {
                int dato;
                std::cout << "Ingresa un entero: ";
                std::cin >> dato;
                heap.push(dato);
                std::cout << "Dato agregado.\n";
                break;
            }
            case 2:
                if (heap.empty()) {
                    std::cout << "El heap esta vacio.\n";
                } else {
                    std::cout << "Dato eliminado: " << heap.pop() << std::endl;
                }
                break;
            case 3:
                if (heap.empty()) {
                    std::cout << "El heap esta vacio.\n";
                } else {
                    std::cout << "Tope: " << heap.top() << std::endl;
                }
                break;
            case 4:
                if (heap.empty()) {
                    std::cout << "El heap esta vacio.\n";
                } else {
                    std::cout << "El heap contiene datos.\n";
                }
                break;
            case 5:
                std::cout << "Cantidad de elementos: " << heap.size() << std::endl;
                break;
            case 6:
                std::cout << "Elementos: ";
                heap.print();
                break;
            case 0:
                std::cout << "Regresando al menu principal...\n";
                break;
            default:
                std::cout << "Opcion no valida.\n";
        }
    }
}

// Pide una lista y la ordena en el sentido seleccionado.
void ejecutarHeapSort() {
    int cantidad;

    std::cout << "Cuantos valores quieres ordenar? ";
    std::cin >> cantidad;

    if (cantidad < 0) {
        std::cout << "La cantidad no puede ser negativa.\n";
        return;
    }

    std::vector<int> datos(cantidad);

    for (int i = 0; i < cantidad; i++) {
        std::cout << "Valor " << i + 1 << ": ";
        std::cin >> datos[i];
    }

    int orden;
    std::cout << "1. Ascendente\n";
    std::cout << "2. Descendente\n";
    std::cout << "Selecciona el orden: ";
    std::cin >> orden;

    if (orden != 1 && orden != 2) {
        std::cout << "Opcion no valida.\n";
        return;
    }

    std::vector<int> resultado = heapSort(datos, orden == 1);

    std::cout << "Lista ordenada: ";
    for (int dato : resultado) {
        std::cout << dato << " ";
    }
    std::cout << std::endl;
}

int main() {
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    int opcion = -1;

    while (opcion != 0) {
        std::cout << "\n===== MENU PRINCIPAL =====\n";
        std::cout << "1. Usar MaxHeap\n";
        std::cout << "2. Usar MinHeap\n";
        std::cout << "3. Aplicar Heap Sort\n";
        std::cout << "0. Salir\n";
        std::cout << "Opcion: ";
        std::cin >> opcion;

        switch (opcion) {
            case 1:
                menuHeap(maxHeap, "MaxHeap");
                break;
            case 2:
                menuHeap(minHeap, "MinHeap");
                break;
            case 3:
                ejecutarHeapSort();
                break;
            case 0:
                std::cout << "Fin del programa.\n";
                break;
            default:
                std::cout << "Opcion no valida.\n";
        }
    }

    return 0;
}