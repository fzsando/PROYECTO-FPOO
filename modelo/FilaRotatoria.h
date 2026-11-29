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
    vector<string> colores() const;
    int getPosicionEmbarque() const;
    int getCapacidad() const;

    void rotar();
    Pasajero pasajeroEnEmbarque();
    Pasajero sacarPasajeroEnEmbarque();
    bool agregarPasajero(Pasajero pasajero);
    bool estaLlena();
    bool estaVacia();
};

#endif
