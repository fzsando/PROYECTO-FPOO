#ifndef FILAESTATICA_H
#define FILAESTATICA_H

#include <queue>
#include "Pasajero.h"
using namespace std;

class FilaEstatica {
private:
    queue<Pasajero> pasajeros;

public:
    void agregarPasajero(Pasajero pasajero);
    Pasajero sacarPrimerPasajero();
    bool estaVacia();
    int cantidad() const;
};

#endif
