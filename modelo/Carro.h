#ifndef CARRO_H
#define CARRO_H
#include "Vehiculo.h"

class Carro : public Vehiculo {

    public:
        Carro();
        int getCapacidad () const override;
};
#endif 