#ifndef BUS_H
#define BUS_H
#include "Vehiculo.h"

class Bus : public Vehiculo {
    int getCapacidad () const override;
};
#endif 