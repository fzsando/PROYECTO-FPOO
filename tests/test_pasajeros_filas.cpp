// Pruebas unitarias: Pasajero, FilaEstatica y FilaRotatoria.
// Compilar y ejecutar con:  make -C tests test
#include <cassert>
#include <iostream>
#include "../modelo/Pasajero.h"
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"

static void pruebaPasajero() {
    Pasajero rojo("ROJO");
    assert(rojo.getColor() == "ROJO");
    assert(!rojo.esVacio());

    Pasajero vacio;
    assert(vacio.getColor() == "");
    assert(vacio.esVacio());
    assert(Pasajero("").esVacio());
}

static void pruebaFilaEstatica() {
    FilaEstatica f;
    assert(f.estaVacia());
    assert(f.cantidad() == 0);
    // sacar de una fila vacia devuelve el pasajero vacio, sin fallar
    assert(f.sacarPrimerPasajero().esVacio());

    f.agregarPasajero(Pasajero("ROJO"));
    f.agregarPasajero(Pasajero("AZUL"));
    f.agregarPasajero(Pasajero("ROJO"));
    assert(!f.estaVacia());
    assert(f.cantidad() == 3);

    // sale en el orden exacto en que entro
    assert(f.sacarPrimerPasajero().getColor() == "ROJO");
    assert(f.cantidad() == 2);
    assert(f.sacarPrimerPasajero().getColor() == "AZUL");
    assert(f.sacarPrimerPasajero().getColor() == "ROJO");
    assert(f.estaVacia());
    assert(f.cantidad() == 0);
}

static void pruebaFilaRotatoriaCreacion() {
    FilaRotatoria r(4);
    assert(r.getCapacidad() == 4);
    assert(r.getCantidad() == 0);
    assert(r.getPosicionEmbarque() == 0);
    assert(r.estaVacia());
    assert(!r.estaLlena());
    assert(r.colores().size() == 4);
    for (const std::string& c : r.colores()) assert(c == "");

    // capacidad invalida: queda en 0 y nada falla
    FilaRotatoria cero(0), negativa(-3);
    assert(cero.getCapacidad() == 0);
    assert(negativa.getCapacidad() == 0);
    assert(!cero.agregarPasajero(Pasajero("ROJO")));
    assert(cero.pasajeroEnEmbarque().esVacio());
    assert(cero.sacarPasajeroEnEmbarque().esVacio());
    cero.rotar();
    assert(cero.getPosicionEmbarque() == 0);
}

static void pruebaFilaRotatoriaAgregarYSacar() {
    FilaRotatoria r(3);
    assert(r.agregarPasajero(Pasajero("ROJO")));
    assert(r.agregarPasajero(Pasajero("AZUL")));
    assert(r.getCantidad() == 2);
    assert(!r.estaVacia());
    assert(!r.estaLlena());
    assert(r.agregarPasajero(Pasajero("VERDE")));
    assert(r.estaLlena());

    // llena: no acepta mas
    assert(!r.agregarPasajero(Pasajero("ROJO")));
    assert(r.getCantidad() == 3);

    // un pasajero vacio no ocupa puesto
    FilaRotatoria otra(3);
    assert(!otra.agregarPasajero(Pasajero("")));
    assert(otra.getCantidad() == 0);

    // el primero agregado queda en embarque
    assert(r.pasajeroEnEmbarque().getColor() == "ROJO");
    assert(r.sacarPasajeroEnEmbarque().getColor() == "ROJO");
    assert(r.getCantidad() == 2);
    // el puesto queda libre y sacar de uno libre devuelve el vacio
    assert(r.pasajeroEnEmbarque().esVacio());
    assert(r.sacarPasajeroEnEmbarque().esVacio());
    assert(r.getCantidad() == 2);

    // un pasajero nuevo ocupa justo el puesto libre en embarque
    assert(r.agregarPasajero(Pasajero("AMARILLO")));
    assert(r.pasajeroEnEmbarque().getColor() == "AMARILLO");
    assert(r.estaLlena());
}

static void pruebaFilaRotatoriaRotar() {
    FilaRotatoria r(3);
    r.agregarPasajero(Pasajero("ROJO"));
    r.agregarPasajero(Pasajero("AZUL"));
    r.agregarPasajero(Pasajero("VERDE"));

    assert(r.getPosicionEmbarque() == 0);
    r.rotar();
    assert(r.getPosicionEmbarque() == 1);
    assert(r.pasajeroEnEmbarque().getColor() == "AZUL");
    r.rotar();
    assert(r.pasajeroEnEmbarque().getColor() == "VERDE");
    r.rotar();   // da la vuelta completa
    assert(r.getPosicionEmbarque() == 0);
    assert(r.pasajeroEnEmbarque().getColor() == "ROJO");

    // rotar no mueve ni pierde pasajeros
    assert(r.getCantidad() == 3);
    std::vector<std::string> c = r.colores();
    assert(c[0] == "ROJO" && c[1] == "AZUL" && c[2] == "VERDE");
}

static void pruebaFilaRotatoriaConHuecos() {
    FilaRotatoria r(4);
    r.agregarPasajero(Pasajero("ROJO"));
    r.agregarPasajero(Pasajero("AZUL"));
    r.rotar();                       // embarque en el puesto 1 (AZUL)
    r.sacarPasajeroEnEmbarque();     // hueco en el puesto 1
    assert(r.getCantidad() == 1);

    // el nuevo pasajero llena el hueco que esta en embarque
    assert(r.agregarPasajero(Pasajero("VERDE")));
    std::vector<std::string> c = r.colores();
    assert(c[0] == "ROJO" && c[1] == "VERDE" && c[2] == "" && c[3] == "");

    // si el puesto en embarque esta libre, el siguiente libre se llena en orden
    r.rotar();                       // embarque en el puesto 2 (libre)
    assert(r.agregarPasajero(Pasajero("AMARILLO")));
    c = r.colores();
    assert(c[2] == "AMARILLO");
    assert(r.getCantidad() == 3);
}

int main() {
    pruebaPasajero();
    pruebaFilaEstatica();
    pruebaFilaRotatoriaCreacion();
    pruebaFilaRotatoriaAgregarYSacar();
    pruebaFilaRotatoriaRotar();
    pruebaFilaRotatoriaConHuecos();
    std::cout << "test_pasajeros_filas: OK" << std::endl;
    return 0;
}
