#ifndef ZONAPARQUEO_H
#define ZONAPARQUEO_H

class Vehiculo;

class ZonaParqueo {
private:
    Vehiculo* vehiculo;

public:
    ZonaParqueo();

    bool estaLibre();
    bool estacionarVehiculo(Vehiculo* vehiculo);
    Vehiculo* getVehiculo();
    void liberarZona();
};

#endif
