#ifndef TablaEncadenamiento_h
#define TablaEncadenamiento_h

#include <list>
#include <stdexcept>
#include <string>
#include <vector>
#include "HashFunctions.h"

// Tabla hash que guarda las colisiones en listas ligadas.
class TablaEncadenamiento {
private:
    std::vector<std::list<std::string>> table;
    std::size_t count;
    HashFunction hash;

public:
    explicit TablaEncadenamiento(std::size_t m, HashFunction function = hashNumeric)
        : table(m), count(0), hash(function) {
        if (m == 0) throw std::invalid_argument("El tamano de tabla debe ser mayor que cero");
    }

    // Inserta al final de la lista y rechaza matriculas repetidas.
    InsertResult insert(const std::string& key) {
        std::size_t index = hash(key, table.size());
        std::size_t comparisons = 0;

        for (const std::string& current : table[index]) {
            comparisons++;
            if (current == key) return {false, index, comparisons};
        }

        table[index].push_back(key);
        count++;
        return {true, index, comparisons};
    }

    // Busca en la lista y cuenta solo las matriculas comparadas.
    SearchResult search(const std::string& key) const {
        std::size_t index = hash(key, table.size());
        std::size_t comparisons = 0;

        for (const std::string& current : table[index]) {
            comparisons++;
            if (current == key) return {true, static_cast<int>(index), comparisons};
        }

        return {false, -1, comparisons};
    }

    // Elimina la matricula de su lista.
    bool erase(const std::string& key) {
        std::size_t index = hash(key, table.size());
        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (*it == key) {
                table[index].erase(it);
                count--;
                return true;
            }
        }
        return false;
    }

    // Imprime todas las casillas, incluidas las listas vacias.
    void print(std::ostream& out) const {
        out << "Tabla por encadenamiento (m=" << table.size() << ")\n";
        for (std::size_t i = 0; i < table.size(); i++) {
            out << "[" << i << "] ";
            if (table[i].empty()) {
                out << "-";
            } else {
                bool first = true;
                for (const std::string& key : table[i]) {
                    if (!first) out << " -> ";
                    out << key;
                    first = false;
                }
            }
            out << "\n";
        }
    }

    // Calcula las estadisticas a partir del contenido actual.
    TableStats stats() const {
        TableStats result;
        result.n = count;
        result.m = table.size();
        std::size_t comparisons = 0;

        for (const std::list<std::string>& bucket : table) {
            if (bucket.empty()) result.empty++;
            if (bucket.size() > result.longestList) result.longestList = bucket.size();
            if (bucket.size() > 1) result.collisions += bucket.size() - 1;
            for (const std::string& key : bucket) {
                comparisons += search(key).probes;
            }
        }

        if (count > 0) {
            result.averageSuccessfulSearch =
                static_cast<double>(comparisons) / static_cast<double>(count);
        }
        return result;
    }

    // Rehash: recorre casillas y listas en el orden indicado y reinserta.
    void rehash(std::size_t newM) {
        if (newM == 0) throw std::invalid_argument("El tamano nuevo debe ser mayor que cero");
        TablaEncadenamiento replacement(newM, hash);
        for (const std::list<std::string>& bucket : table) {
            for (const std::string& key : bucket) replacement.insert(key);
        }
        *this = replacement;
    }

    std::size_t size() const { return count; }
    std::size_t capacity() const { return table.size(); }
};

#endif
