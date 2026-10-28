#ifndef ZONAPARQUEO_H
#define ZONAPARQUEO_H

class Vehiculo;

class ZonaParqueo {
private:
    int numero;
    Vehiculo* vehiculo;

public:
    ZonaParqueo(int numero = 0);

    bool estaLibre();
    void ocupar(Vehiculo* v);
    void liberar();
    Vehiculo* getVehiculo();
};

#endif
