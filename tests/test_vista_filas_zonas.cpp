// Pruebas unitarias: la vista de consola muestra filas y zonas.
#include <cassert>
#include <iostream>
#include <sstream>
#include "../vista/Vista.h"
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"
#include "../modelo/GestorParqueo.h"
#include "../modelo/Carro.h"

// ejecuta algo y devuelve lo que imprimio por consola
template <typename F>
static std::string capturar(F accion) {
    std::ostringstream salida;
    std::streambuf* original = std::cout.rdbuf(salida.rdbuf());
    accion();
    std::cout.rdbuf(original);
    return salida.str();
}

static bool contiene(const std::string& texto, const std::string& buscado) {
    return texto.find(buscado) != std::string::npos;
}

int main() {
    Vista vista;

    FilaEstatica e; FilaRotatoria r(3);
    e.agregarPasajero(Pasajero("VERDE"));
    e.agregarPasajero(Pasajero("VERDE"));
    r.agregarPasajero(Pasajero("ROJO"));
    r.agregarPasajero(Pasajero("AZUL"));

    std::string filas = capturar([&]() { vista.mostrarFilas(e, r); });
    assert(contiene(filas, ">ROJO<"));       // el puesto en embarque se resalta
    assert(contiene(filas, "[AZUL]"));
    assert(contiene(filas, "[libre]"));
    assert(contiene(filas, "quedan 2"));

    r.rotar();
    filas = capturar([&]() { vista.mostrarFilas(e, r); });
    assert(contiene(filas, ">AZUL<") && contiene(filas, "[ROJO]"));

    GestorParqueo g;
    Carro rojo(1, "ROJO", 0, 0, 4, 7);
    g.estacionar(&rojo);
    rojo.subirPasajeros(Pasajero("ROJO"));
    std::string zonas = capturar([&]() { vista.mostrarZonas(g.getZonas()); });
    assert(contiene(zonas, "zona 1: CARRO #7 ROJO (1/4)"));
    assert(contiene(zonas, "zona 2: libre"));
    assert(contiene(zonas, "zona 4: libre"));

    std::cout << "test_vista_filas_zonas: OK" << std::endl;
    return 0;
}
