#ifndef EVIDENCE4_ROUTE_H
#define EVIDENCE4_ROUTE_H

#include <string>

// Datos de un medio de transporte para una conexión dirigida.
struct TransportData {
    bool exists = false;
    int timeMinutes = 0;
    int distanceKm = 0;
};

// Representa un renglón válido del archivo y conserva su dirección.
struct Route {
    std::string origin;
    std::string destination;
    TransportData train;
    TransportData car;
    int lineNumber = 0;
};

#endif