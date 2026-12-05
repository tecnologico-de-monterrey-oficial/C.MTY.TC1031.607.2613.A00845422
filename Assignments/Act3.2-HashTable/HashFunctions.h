#ifndef HashFunctions_h
#define HashFunctions_h

#include <cctype>
#include <cstddef>
#include <stdexcept>
#include <string>

// Funciones hash utilizadas en la actividad.
enum class HashMode {
    NumericMod,       // Numero de la matricula modulo m.
    PolynomialBase31, // Todos los caracteres, incluida la A, en base 31.
    FNV1a             // Funcion propia: mezcla cada caracter con FNV-1a.
};

using HashFunction = std::size_t (*)(const std::string&, std::size_t);

// Comprueba el formato A00000000 y convierte los ocho digitos a un numero.
inline unsigned long long matriculaNumber(const std::string& key) {
    if (key.size() != 9 || key[0] != 'A') {
        throw std::invalid_argument("La matricula debe tener formato A00000000");
    }

    unsigned long long number = 0;
    for (std::size_t i = 1; i < key.size(); i++) {
        if (!std::isdigit(static_cast<unsigned char>(key[i]))) {
            throw std::invalid_argument("La matricula debe tener ocho digitos");
        }
        number = number * 10 + static_cast<unsigned long long>(key[i] - '0');
    }
    return number;
}

// Hash indicado en la actividad: los digitos sin A modulo m.
inline std::size_t hashNumeric(const std::string& key, std::size_t m) {
    if (m == 0) throw std::invalid_argument("El tamano de tabla debe ser mayor que cero");
    return static_cast<std::size_t>(matriculaNumber(key) % m);
}

// Hash polinomial de la cadena completa, incluida la letra A.
inline std::size_t hashPolynomial31(const std::string& key, std::size_t m) {
    if (m == 0) throw std::invalid_argument("El tamano de tabla debe ser mayor que cero");
    std::size_t value = 0;
    for (unsigned char character : key) {
        value = (value * 31 + character) % m;
    }
    return value;
}

// Funcion propia FNV-1a: cada caracter altera el estado antes de reducirlo.
inline std::size_t hashFNV1a(const std::string& key, std::size_t m) {
    if (m == 0) throw std::invalid_argument("El tamano de tabla debe ser mayor que cero");
    unsigned long long value = 14695981039346656037ULL;
    for (unsigned char character : key) {
        value ^= character;
        value *= 1099511628211ULL;
    }
    return static_cast<std::size_t>(value % m);
}

inline HashFunction hashFunction(HashMode mode) {
    switch (mode) {
        case HashMode::PolynomialBase31: return hashPolynomial31;
        case HashMode::FNV1a: return hashFNV1a;
        case HashMode::NumericMod:
        default: return hashNumeric;
    }
}

inline const char* hashModeName(HashMode mode) {
    switch (mode) {
        case HashMode::PolynomialBase31: return "Polinomial base 31 (con la A)";
        case HashMode::FNV1a: return "FNV-1a (propia)";
        case HashMode::NumericMod:
        default: return "Numero mod m";
    }
}

struct InsertResult {
    bool inserted;
    std::size_t position;
    std::size_t probes;
};

struct SearchResult {
    bool found;
    int position;
    std::size_t probes;
};

struct TableStats {
    std::size_t n = 0;
    std::size_t m = 0;
    std::size_t empty = 0;
    std::size_t collisions = 0;
    std::size_t longestList = 0;
    std::size_t longestBlock = 0;
    std::size_t deleted = 0;
    double averageSuccessfulSearch = 0.0;
};

#endif
