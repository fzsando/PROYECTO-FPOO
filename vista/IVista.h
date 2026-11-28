#ifndef IVISTA_H
#define IVISTA_H

#include <string>

class Tablero;
class FilaEstatica;
class FilaRotatoria;
class ZonaParqueo;

class IVista {
public:
    virtual ~IVista() = default;
    virtual void mostrarTablero(Tablero& t) = 0;
    virtual void mostrarFilas(FilaEstatica& e, FilaRotatoria& r) = 0;
    virtual void mostrarZonas(ZonaParqueo z[]) = 0;
    virtual void mostrarMensaje(std::string m) = 0;
    virtual int pedirSeleccion() = 0;

    // metodos para animaciones y pantallas finales en gui
    virtual void reiniciarNivel() {}
    virtual void actualizarPantalla() {}
    virtual void pausar(float segundos) { (void)segundos; }
    virtual void mostrarVictoria(std::string m) { mostrarMensaje(m); }
    virtual void mostrarDerrota(std::string m) { mostrarMensaje(m); }
    virtual bool estaActiva() const { return true; }
};

#endif