#ifndef TablaSondeoLineal_h
#define TablaSondeoLineal_h

#include <stdexcept>
#include <string>
#include <vector>
#include "HashFunctions.h"

enum class CellState { Empty, Occupied, Deleted };

struct HashCell {
    std::string key;
    CellState state = CellState::Empty;
};

// Tabla hash con direccionamiento abierto y sondeo lineal.
class TablaSondeoLineal {
private:
    std::vector<HashCell> table;
    std::size_t count;
    bool useTombstones;
    HashFunction hash;

public:
    explicit TablaSondeoLineal(std::size_t m, bool tombstones = true,
                               HashFunction function = hashNumeric)
        : table(m), count(0), useTombstones(tombstones), hash(function) {
        if (m == 0) throw std::invalid_argument("El tamano de tabla debe ser mayor que cero");
    }

    // Busca antes de insertar para evitar duplicados.
    // Si hay lapidas, recuerda la primera, pero sigue hasta una VACIA
    // (o hasta revisar m casillas) para confirmar que no exista la matricula.
    InsertResult insert(const std::string& key) {
        const std::size_t m = table.size();
        const std::size_t home = hash(key, m);
        std::size_t firstDeleted = m;
        std::size_t probes = 0;

        for (std::size_t step = 0; step < m; step++) {
            std::size_t index = (home + step) % m;
            probes++;
            const HashCell& cell = table[index];

            if (cell.state == CellState::Occupied && cell.key == key) {
                return {false, index, probes};
            }

            if (cell.state == CellState::Deleted && useTombstones && firstDeleted == m) {
                firstDeleted = index;
            }

            if (cell.state == CellState::Empty) {
                std::size_t destination =
                    (useTombstones && firstDeleted != m) ? firstDeleted : index;
                table[destination].key = key;
                table[destination].state = CellState::Occupied;
                count++;
                return {true, destination, probes};
            }
        }

        // La tabla no tuvo casilla VACIA: aun se puede reutilizar una lapida.
        if (useTombstones && firstDeleted != m) {
            table[firstDeleted].key = key;
            table[firstDeleted].state = CellState::Occupied;
            count++;
            return {true, firstDeleted, probes};
        }

        return {false, m, probes};
    }

    // Una busqueda continua a traves de lapidas y termina en VACIA.
    SearchResult search(const std::string& key) const {
        const std::size_t m = table.size();
        const std::size_t home = hash(key, m);

        for (std::size_t step = 0; step < m; step++) {
            std::size_t index = (home + step) % m;
            std::size_t probes = step + 1;
            const HashCell& cell = table[index];

            if (cell.state == CellState::Empty) {
                return {false, -1, probes};
            }

            if (cell.state == CellState::Occupied && cell.key == key) {
                return {true, static_cast<int>(index), probes};
            }
        }

        return {false, -1, m};
    }

    // Elimina marcando una lapida o dejando la casilla VACIA en modo de prueba.
    bool erase(const std::string& key) {
        SearchResult result = search(key);
        if (!result.found) return false;

        HashCell& cell = table[static_cast<std::size_t>(result.position)];
        cell.key.clear();
        cell.state = useTombstones ? CellState::Deleted : CellState::Empty;
        count--;
        return true;
    }

    // Imprime cada casilla, su estado y el hash inicial de cada matricula.
    void print(std::ostream& out) const {
        out << "Tabla por sondeo lineal (m=" << table.size() << ")\n";
        for (std::size_t i = 0; i < table.size(); i++) {
            out << "[" << i << "] ";
            if (table[i].state == CellState::Empty) {
                out << "VACIA";
            } else if (table[i].state == CellState::Deleted) {
                out << "BORRADA";
            } else {
                out << table[i].key << " (h=" << hash(table[i].key, table.size()) << ")";
            }
            out << "\n";
        }
    }

    // Calcula estadisticas actuales; las lapidas cuentan como parte de un bloque.
    TableStats stats() const {
        TableStats result;
        result.n = count;
        result.m = table.size();
        std::size_t totalProbes = 0;
        std::size_t occupiedOrDeleted = 0;

        for (std::size_t i = 0; i < table.size(); i++) {
            if (table[i].state == CellState::Empty) {
                result.empty++;
            } else {
                occupiedOrDeleted++;
                if (table[i].state == CellState::Deleted) {
                    result.deleted++;
                } else {
                    if (hash(table[i].key, table.size()) != i) result.collisions++;
                    totalProbes += search(table[i].key).probes;
                }
            }
        }

        if (count > 0) {
            result.averageSuccessfulSearch =
                static_cast<double>(totalProbes) / static_cast<double>(count);
        }

        // Si toda la tabla esta ocupada o borrada, el bloque abarca m casillas.
        if (occupiedOrDeleted == table.size()) {
            result.longestBlock = table.size();
        } else {
            std::size_t current = 0;
            for (std::size_t step = 0; step < table.size() * 2; step++) {
                std::size_t index = step % table.size();
                if (table[index].state != CellState::Empty) {
                    current++;
                    if (current > table.size()) current = table.size();
                    if (current > result.longestBlock) result.longestBlock = current;
                } else {
                    current = 0;
                }
            }
        }

        return result;
    }

    // Rehash recorre las casillas viejas de menor a mayor; no copia lapidas.
    void rehash(std::size_t newM) {
        if (newM == 0) throw std::invalid_argument("El tamano nuevo debe ser mayor que cero");
        TablaSondeoLineal replacement(newM, useTombstones, hash);
        for (const HashCell& cell : table) {
            if (cell.state == CellState::Occupied) replacement.insert(cell.key);
        }
        *this = replacement;
    }

    std::size_t size() const { return count; }
    std::size_t capacity() const { return table.size(); }
    bool hasTombstones() const { return useTombstones; }
};

#endif
