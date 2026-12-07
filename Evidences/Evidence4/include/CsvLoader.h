#ifndef EVIDENCE4_CSV_LOADER_H
#define EVIDENCE4_CSV_LOADER_H

#include <climits>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "NameNormalizer.h"
#include "Route.h"

struct DiscardedLine {
    int lineNumber = 0;
    std::string reason;
};

struct LoadResult {
    // Cuenta renglones de datos; no incluye el encabezado.
    std::size_t rowsRead = 0;
    std::vector<Route> routes;
    std::vector<DiscardedLine> discarded;
};

inline std::string trimField(const std::string& text) {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = text.find_first_not_of(whitespace);

    if (first == std::string::npos) {
        return "";
    }

    const std::size_t last = text.find_last_not_of(whitespace);
    return text.substr(first, last - first + 1);
}

inline std::vector<std::string> splitCsvRow(const std::string& line) {
    std::vector<std::string> fields;
    std::size_t start = 0;

    while (true) {
        const std::size_t comma = line.find(',', start);

        if (comma == std::string::npos) {
            fields.push_back(trimField(line.substr(start)));
            break;
        }

        fields.push_back(
            trimField(line.substr(start, comma - start))
        );
        start = comma + 1;
    }

    return fields;
}

inline bool containsOnlyDigits(const std::string& text) {
    if (text.empty()) {
        return false;
    }

    for (char character : text) {
        if (character < '0' || character > '9') {
            return false;
        }
    }

    return true;
}

inline bool parseNonnegativeNumber(
    const std::string& text,
    long long& value
) {
    if (!containsOnlyDigits(text)) {
        return false;
    }

    try {
        std::size_t charactersRead = 0;
        value = std::stoll(text, &charactersRead);
        return charactersRead == text.size();
    }
    catch (const std::exception&) {
        return false;
    }
}

inline bool parseDuration(
    const std::string& text,
    int& totalMinutes
) {
    const std::size_t colon = text.find(':');

    if (colon == std::string::npos ||
        colon == 0 ||
        colon != text.rfind(':')) {
        return false;
    }

    const std::string hoursText = text.substr(0, colon);
    const std::string minutesText = text.substr(colon + 1);

    if (!containsOnlyDigits(hoursText) ||
        minutesText.size() != 2 ||
        !containsOnlyDigits(minutesText)) {
        return false;
    }

    long long hours = 0;
    long long minutes = 0;

    if (!parseNonnegativeNumber(hoursText, hours) ||
        !parseNonnegativeNumber(minutesText, minutes)) {
        return false;
    }

    if (minutes > 59 ||
        hours > (static_cast<long long>(INT_MAX) - minutes) / 60) {
        return false;
    }

    totalMinutes = static_cast<int>(hours * 60 + minutes);
    return true;
}

inline bool parsePositiveDistance(
    const std::string& text,
    int& distanceKm
) {
    long long distance = 0;

    if (!parseNonnegativeNumber(text, distance) ||
        distance <= 0 ||
        distance > INT_MAX) {
        return false;
    }

    distanceKm = static_cast<int>(distance);
    return true;
}

inline bool parseTransport(
    const std::string& timeText,
    const std::string& distanceText,
    const std::string& transportName,
    TransportData& transport,
    std::string& reason
) {
    if (timeText.empty() && distanceText.empty()) {
        transport.exists = false;
        transport.timeMinutes = 0;
        transport.distanceKm = 0;
        return true;
    }

    if (timeText.empty() || distanceText.empty()) {
        reason = "datos incompletos para " + transportName;
        return false;
    }

    int timeMinutes = 0;

    if (!parseDuration(timeText, timeMinutes)) {
        reason = "tiempo de " + transportName +
                 " invalido; se esperaba h:mm con minutos de 00 a 59";
        return false;
    }

    int distanceKm = 0;

    if (!parsePositiveDistance(distanceText, distanceKm)) {
        reason = "distancia de " + transportName +
                 " invalida; debe ser un entero positivo";
        return false;
    }

    transport.exists = true;
    transport.timeMinutes = timeMinutes;
    transport.distanceKm = distanceKm;
    return true;
}

inline bool parseRouteFields(
    const std::vector<std::string>& fields,
    int lineNumber,
    Route& route,
    std::string& reason
) {
    if (fields.size() != 6) {
        reason = "se esperaban 6 campos y se encontraron " +
                 std::to_string(fields.size());
        return false;
    }

    route.origin = fields[0];
    route.destination = fields[1];
    route.lineNumber = lineNumber;

    if (route.origin.empty()) {
        reason = "la ciudad de origen esta vacia";
        return false;
    }

    if (route.destination.empty()) {
        reason = "la ciudad de destino esta vacia";
        return false;
    }

    if (normalizeCityName(route.origin) ==
        normalizeCityName(route.destination)) {
        reason = "el origen y el destino representan la misma ciudad";
        return false;
    }

    if (!parseTransport(
            fields[2],
            fields[3],
            "tren",
            route.train,
            reason)) {
        return false;
    }

    if (!parseTransport(
            fields[4],
            fields[5],
            "carro",
            route.car,
            reason)) {
        return false;
    }

    if (!route.train.exists && !route.car.exists) {
        reason = "no hay datos de tren ni de carro";
        return false;
    }

    return true;
}

inline bool isDuplicateRoute(
    const std::vector<Route>& validRoutes,
    const Route& candidate
) {
    const std::string candidateOrigin =
        normalizeCityName(candidate.origin);
    const std::string candidateDestination =
        normalizeCityName(candidate.destination);

    for (const Route& route : validRoutes) {
        if (normalizeCityName(route.origin) == candidateOrigin &&
            normalizeCityName(route.destination) == candidateDestination) {
            return true;
        }
    }

    return false;
}

inline LoadResult loadRoutes(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error(
            "No se pudo abrir el archivo: " + filename
        );
    }

    std::string line;

    if (!std::getline(file, line)) {
        throw std::runtime_error("El archivo esta vacio");
    }

    LoadResult result;
    int lineNumber = 1;

    while (std::getline(file, line)) {
        lineNumber++;
        result.rowsRead++;

        const std::vector<std::string> fields = splitCsvRow(line);
        Route route;
        std::string reason;

        if (!parseRouteFields(fields, lineNumber, route, reason)) {
            result.discarded.push_back({lineNumber, reason});
            continue;
        }

        if (isDuplicateRoute(result.routes, route)) {
            result.discarded.push_back({
                lineNumber,
                "conexion dirigida repetida; se conserva la primera"
            });
            continue;
        }

        result.routes.push_back(route);
    }

    if (file.bad()) {
        throw std::runtime_error(
            "Ocurrio un error al leer el archivo: " + filename
        );
    }

    return result;
}

#endif