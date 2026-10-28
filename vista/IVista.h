#ifndef IVISTA_H
#define IVISTA_H

#include <string>
// Solo declaramos las clases para que el compilador sepa que existen
class Tablero;
class FilaEstatica;
class FilaRotatoria;
class ZonaParqueo;

class IVista {
public:
    virtual void mostrarTablero(Tablero& t) = 0;
    virtual void mostrarFilas(FilaEstatica& e, FilaRotatoria& r) = 0;
    virtual void mostrarZonas(ZonaParqueo z[]) = 0;
    virtual void mostrarMensaje(std::string m) = 0;
    virtual int pedirSeleccion() = 0;
};

#endif