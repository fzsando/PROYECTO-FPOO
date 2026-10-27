#ifndef FILAROTATORIA_H
#define FILAROTATORIA_H

#include <vector>
#include "Pasajero.h"
using namespace std;

class FilaRotatoria {
private:
    vector<Pasajero> pasajeros;
    int capacidad;
    int cantidad;
    int posicionEmbarque;

public:
    FilaRotatoria(int capacidad);

    bool estaVacia();
    bool estaLlena();
    int getCantidad();

    void agregarPasajero(Pasajero pasajero);
    Pasajero obtenerPasajeroEmbarque();
    void eliminarPasajeroEmbarque();
    void girar();
};

#endif
