#ifndef BUS_H
#define BUS_H
#include "Vehiculo.h"

class Bus : public Vehiculo {
    private: 
        const double largo=0;
        const double ancho=0;//tamaño de este objeto por confirmar

    public:
        void mover();
};
#endif 