#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "HashFunctions.h"
#include "TablaEncadenamiento.h"
#include "TablaSondeoLineal.h"

const std::vector<std::string> deletions = {
    "A01287161", "A01287044", "A00844802"
};

const std::vector<std::string> lookups = {
    "A01724225", "A00846007", "A00844457",
    "A00845422", "A00843645", "A01287161"
};

const std::vector<std::string> additions = {
    "A00846007", "A01700026", "A01287161", "A01700009"
};

// Lee y valida una matricula por linea, conservando el orden del CSV.
std::vector<std::string> loadStudents(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) throw std::runtime_error("No se pudo abrir " + filename);

    std::vector<std::string> students;
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        matriculaNumber(line); // Valida el formato A00000000.
        students.push_back(line);
    }

    if (students.size() != 28) {
        throw std::runtime_error("Students.csv debe contener exactamente 28 matriculas");
    }
    return students;
}

void printStats(std::ostream& out, const TableStats& stats, bool chaining) {
    out << "n=" << stats.n << ", m=" << stats.m
        << ", alpha=" << std::fixed << std::setprecision(3)
        << static_cast<double>(stats.n) / stats.m
        << ", vacias=" << stats.empty
        << ", colisiones=" << stats.collisions;

    if (chaining) {
        out << ", lista mas larga=" << stats.longestList;
    } else {
        out << ", bloque mas largo=" << stats.longestBlock
            << ", BORRADAS=" << stats.deleted;
    }

    out << ", promedio busqueda exitosa=" << std::setprecision(3)
        << stats.averageSuccessfulSearch << "\n";
}

void printChainSearches(std::ostream& out, const TablaEncadenamiento& table) {
    out << "Busquedas (encadenamiento):\n";
    for (const std::string& key : lookups) {
        SearchResult result = table.search(key);
        out << "  " << key << ": " << (result.found ? "ENCONTRADA" : "NO encontrada")
            << ", comparaciones=" << result.probes;
        if (result.found) out << ", casilla=" << result.position;
        out << "\n";
    }
}

void printProbeSearches(std::ostream& out, const TablaSondeoLineal& table,
                        const std::string& label) {
    out << "Busquedas (" << label << "):\n";
    for (const std::string& key : lookups) {
        SearchResult result = table.search(key);
        out << "  " << key << ": " << (result.found ? "ENCONTRADA" : "NO encontrada")
            << ", sondeos=" << result.probes;
        if (result.found) out << ", casilla=" << result.position;
        out << "\n";
    }
}

std::string runChaining(const std::vector<std::string>& students) {
    std::ostringstream out;
    TablaEncadenamiento table(31);

    out << "PARTE 1 Y 2 - ENCADENAMIENTO\n";
    out << "Hash: numero de matricula sin A modulo m.\n\n";
    out << "PASO 1: carga inicial, m=31\n";
    for (const std::string& key : students) table.insert(key);
    table.print(out);
    const TableStats initialStats = table.stats();
    printStats(out, initialStats, true);

    out << "\nPASO 2: bajas\n";
    for (const std::string& key : deletions) {
        bool removed = table.erase(key);
        out << "  " << key << ": " << (removed ? "eliminada" : "no encontrada") << "\n";
    }
    table.print(out);

    out << "\nPASO 3: busquedas\n";
    printChainSearches(out, table);

    out << "\nPASO 4: altas\n";
    for (const std::string& key : additions) {
        InsertResult result = table.insert(key);
        out << "  " << key << ": " << (result.inserted ? "insertada" : "rechazada (duplicada)")
            << ", casilla=" << result.position
            << ", comparaciones=" << result.probes << "\n";
    }

    out << "\nPASO 5: estadisticas despues de las altas\n";
    table.print(out);
    const TableStats afterAdditions = table.stats();
    printStats(out, afterAdditions, true);
    out << "Comparacion con paso 1: n inicial=" << initialStats.n
        << ", n actual=" << afterAdditions.n
        << "; promedio inicial=" << initialStats.averageSuccessfulSearch
        << ", promedio actual=" << afterAdditions.averageSuccessfulSearch
        << (initialStats.averageSuccessfulSearch == afterAdditions.averageSuccessfulSearch
                ? " (sin cambio)\n" : " (cambio)\n");

    out << "\nPASO 6: rehash a m=67\n";
    table.rehash(67);
    table.print(out);
    printStats(out, table.stats(), true);
    return out.str();
}

std::string runLinearProbing(const std::vector<std::string>& students) {
    std::ostringstream out;
    TablaSondeoLineal table(31, true);
    TablaSondeoLineal withoutTombstones(31, false);

    out << "PARTE 1 Y 2 - SONDEO LINEAL\n";
    out << "Hash: numero de matricula sin A modulo m.\n";
    out << "Colisiones en estadisticas: ocupadas desplazadas de su casilla hash inicial.\n\n";
    out << "PASO 1: carga inicial, m=31\n";
    for (const std::string& key : students) {
        table.insert(key);
        withoutTombstones.insert(key);
    }
    table.print(out);
    const TableStats initialStats = table.stats();
    printStats(out, initialStats, false);

    out << "\nPASO 2: bajas (tabla con lapidas)\n";
    for (const std::string& key : deletions) {
        bool removed = table.erase(key);
        out << "  " << key << ": " << (removed ? "marcada BORRADA" : "no encontrada") << "\n";
    }
    table.print(out);
    printStats(out, table.stats(), false);

    out << "\nPASO 2 adicional: bajas en modo sin lapidas\n";
    for (const std::string& key : deletions) {
        bool removed = withoutTombstones.erase(key);
        out << "  " << key << ": " << (removed ? "casilla dejada VACIA" : "no encontrada") << "\n";
    }
    withoutTombstones.print(out);

    out << "\nPASO 3: busquedas con lapidas\n";
    printProbeSearches(out, table, "lapidas");
    out << "\nPASO 3: las mismas busquedas sin lapidas\n";
    printProbeSearches(out, withoutTombstones, "sin lapidas");
    std::size_t falseMisses = 0;
    for (const std::string& key : lookups) {
        if (table.search(key).found && !withoutTombstones.search(key).found) falseMisses++;
    }
    out << "Fallos falsos sin lapidas (de las busquedas pedidas): " << falseMisses << "\n";

    out << "\nPASO 4: altas en la tabla con lapidas\n";
    for (const std::string& key : additions) {
        InsertResult result = table.insert(key);
        if (result.inserted) {
            out << "  " << key << ": insertada en casilla " << result.position
                << ", sondeos=" << result.probes << "\n";
        } else if (result.position < table.capacity()) {
            out << "  " << key << ": rechazada (duplicada) en casilla " << result.position
                << ", sondeos=" << result.probes << "\n";
        } else {
            out << "  " << key << ": rechazada (tabla llena), sondeos="
                << result.probes << "\n";
        }
    }
    table.print(out);

    out << "\nPASO 5: estadisticas despues de las altas\n";
    const TableStats afterAdditions = table.stats();
    printStats(out, afterAdditions, false);
    out << "Comparacion con paso 1: n inicial=" << initialStats.n
        << ", n actual=" << afterAdditions.n
        << "; promedio inicial=" << initialStats.averageSuccessfulSearch
        << ", promedio actual=" << afterAdditions.averageSuccessfulSearch
        << (initialStats.averageSuccessfulSearch == afterAdditions.averageSuccessfulSearch
                ? " (sin cambio)\n" : " (cambio)\n");

    out << "\nPASO 6: rehash a m=67 (las lapidas no se copian)\n";
    table.rehash(67);
    table.print(out);
    printStats(out, table.stats(), false);
    return out.str();
}

// Compara las tres funciones hash con ambas representaciones, sin bajas.
void compareHashFunctions(const std::vector<std::string>& students) {
    const HashMode modes[] = {
        HashMode::NumericMod,
        HashMode::PolynomialBase31,
        HashMode::FNV1a
    };
    const std::size_t sizes[] = {31, 67};

    std::cout << "Funcion | m | enc vacias | lista max | enc colisiones | sondeo vacias | bloque max | sondeo colisiones | promedio enc | promedio sondeo\n";
    for (HashMode mode : modes) {
        for (std::size_t m : sizes) {
            TablaEncadenamiento chain(m, hashFunction(mode));
            TablaSondeoLineal probe(m, true, hashFunction(mode));
            for (const std::string& key : students) {
                chain.insert(key);
                probe.insert(key);
            }

            TableStats a = chain.stats();
            TableStats b = probe.stats();
            std::cout << hashModeName(mode) << " | " << m
                      << " | " << a.empty << " | " << a.longestList
                      << " | " << a.collisions << " | " << b.empty
                      << " | " << b.longestBlock << " | " << b.collisions
                      << " | " << std::fixed << std::setprecision(3)
                      << a.averageSuccessfulSearch << " | "
                      << b.averageSuccessfulSearch << "\n";
        }
    }
}

int main(int argc, char* argv[]) {
    try {
        std::vector<std::string> students = loadStudents("Students.csv");

        if (argc > 1 && std::string(argv[1]) == "--comparar-hash") {
            compareHashFunctions(students);
            return 0;
        }

        std::string chainOutput = runChaining(students);
        std::string probeOutput = runLinearProbing(students);

        std::ofstream chainFile("encadenamiento.out");
        std::ofstream probeFile("sondeo.out");
        if (!chainFile || !probeFile) {
            throw std::runtime_error("No se pudieron crear los archivos .out");
        }

        chainFile << chainOutput;
        probeFile << probeOutput;

        std::cout << chainOutput << "\n" << probeOutput;
        std::cout << "\nArchivos generados: encadenamiento.out y sondeo.out\n";
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }

    return 0;
}
