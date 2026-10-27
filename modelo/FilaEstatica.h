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
    bool estaVacia();
    Pasajero obtenerPrimerPasajero();
    void eliminarPrimerPasajero();
    int cantidadPasajeros();
};

#endif
