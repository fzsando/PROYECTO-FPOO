#ifndef CARRO_H
#define CARRO_H
#include "Vehiculo.h"

class Carro : public Vehiculo {
    private: 
        const double largo=0;
        const double ancho=0;//tamaño de este objeto por confirmar 
    public:
        void mover ();
        
};
#endif 