// Pruebas unitarias: Vehiculo (parte de pasajeros), Carro, Bus, ZonaParqueo y GestorParqueo.
#include <cassert>
#include <iostream>
#include "../modelo/Carro.h"
#include "../modelo/Bus.h"
#include "../modelo/ZonaParqueo.h"
#include "../modelo/GestorParqueo.h"

static void pruebaVehiculoPasajeros() {
    Carro c(1, "ROJO", 0, 0, 2, 7);
    assert(c.getCapacidad() == 2);
    assert(c.getId() == 7);
    assert(c.getTipo() == "CARRO");
    assert(c.getColor() == "ROJO");
    assert(c.getOcupados() == 0);
    assert(!c.estaLleno());

    // un pasajero de otro color no sube
    assert(!c.subirPasajeros(Pasajero("AZUL")));
    assert(c.getOcupados() == 0);

    assert(c.subirPasajeros(Pasajero("ROJO")));
    assert(c.getOcupados() == 1);
    assert(!c.estaLleno());
    assert(c.subirPasajeros(Pasajero("ROJO")));
    assert(c.estaLleno());

    // lleno: no sube nadie mas
    assert(!c.subirPasajeros(Pasajero("ROJO")));
    assert(c.getOcupados() == 2);

    // el pasajero vacio nunca sube
    Bus b(2, "VERDE", 0, 0, 3, 1);
    assert(!b.subirPasajeros(Pasajero("")));
}

static void pruebaCapacidadesYTipos() {
    // sin capacidad explicita se usan los valores por defecto
    Carro porDefecto(1, "ROJO", 0, 0);
    Bus busPorDefecto(1, "ROJO", 0, 0);
    assert(porDefecto.getCapacidad() == Carro::CAPACIDAD_POR_DEFECTO);
    assert(busPorDefecto.getCapacidad() == Bus::CAPACIDAD_POR_DEFECTO);

    // una capacidad invalida tambien cae en el valor por defecto
    Carro invalido(1, "ROJO", 0, 0, 0);
    assert(invalido.getCapacidad() == Carro::CAPACIDAD_POR_DEFECTO);

    // capacidad que viene del nivel
    Bus bus(3, "AZUL", 1, 1, 6, 2);
    assert(bus.getCapacidad() == 6);
    assert(bus.getTipo() == "BUS");
    assert(bus.getLargo() == 3 && bus.getAncho() == 1);
    Carro carro(3, "AZUL", 1, 1, 4, 3);
    assert(carro.getLargo() == 2 && carro.getAncho() == 1);

    // polimorfismo: se usan a traves de Vehiculo*
    Vehiculo* v[2] = { &bus, &carro };
    assert(v[0]->getTipo() == "BUS" && v[1]->getTipo() == "CARRO");
    assert(v[0]->getCapacidad() == 6 && v[1]->getCapacidad() == 4);
}

static void pruebaZonaParqueo() {
    ZonaParqueo z(3);
    assert(z.getNumero() == 3);
    assert(z.estaLibre());
    assert(z.getVehiculo() == nullptr);

    Carro a(1, "ROJO", 0, 0, 4, 1), b(1, "AZUL", 0, 0, 4, 2);
    assert(!z.ocupar(nullptr));
    assert(z.estaLibre());
    assert(z.ocupar(&a));
    assert(!z.estaLibre());
    assert(z.getVehiculo() == &a);

    // ocupada: no acepta otro vehiculo
    assert(!z.ocupar(&b));
    assert(z.getVehiculo() == &a);

    z.liberar();
    assert(z.estaLibre());
    assert(z.getVehiculo() == nullptr);
    assert(z.ocupar(&b));

    // zona por defecto
    ZonaParqueo sinNumero;
    assert(sinNumero.getNumero() == 0 && sinNumero.estaLibre());
}

static void pruebaGestorParqueo() {
    GestorParqueo g;
    assert(GestorParqueo::NUM_ZONAS == 4);
    assert(g.cantidadOcupadas() == 0);
    assert(g.hayZonaLibre());
    assert(!g.todasOcupadas());
    assert(!g.hayVehiculoConAsientos());
    for (int i = 0; i < 4; i++) {
        assert(g.getZonas()[i].getNumero() == i + 1);
        assert(g.getZonas()[i].estaLibre());
    }

    Carro rojo(1, "ROJO", 0, 0, 2, 1);
    Carro azul(1, "AZUL", 0, 0, 2, 2);
    Bus verde(1, "VERDE", 0, 0, 3, 3);
    Bus amarillo(1, "AMARILLO", 0, 0, 3, 4);
    Carro extra(1, "ROJO", 0, 0, 2, 5);

    assert(!g.estacionar(nullptr));
    assert(g.estacionar(&rojo));
    assert(g.estacionar(&azul));
    assert(g.cantidadOcupadas() == 2);
    assert(g.getZonas()[0].getVehiculo() == &rojo);   // primera zona libre
    assert(g.getZonas()[1].getVehiculo() == &azul);
    assert(g.hayVehiculoConAsientos());

    // busqueda por color
    assert(g.buscarVehiculoParaColor("ROJO") == &rojo);
    assert(g.buscarVehiculoParaColor("AZUL") == &azul);
    assert(g.buscarVehiculoParaColor("VERDE") == nullptr);
    assert(g.buscarVehiculoParaColor("") == nullptr);

    // un vehiculo lleno no recibe mas pasajeros
    rojo.subirPasajeros(Pasajero("ROJO"));
    rojo.subirPasajeros(Pasajero("ROJO"));
    assert(rojo.estaLleno());
    assert(g.buscarVehiculoParaColor("ROJO") == nullptr);

    // 4 zonas ocupadas: no se puede estacionar un quinto vehiculo
    assert(g.estacionar(&verde));
    assert(g.estacionar(&amarillo));
    assert(g.todasOcupadas());
    assert(!g.hayZonaLibre());
    assert(g.cantidadOcupadas() == 4);
    assert(!g.estacionar(&extra));

    // liberar deja la zona disponible otra vez
    assert(g.liberar(&rojo));
    assert(!g.liberar(&rojo));          // ya no estaba estacionado
    assert(!g.liberar(nullptr));
    assert(g.hayZonaLibre());
    assert(g.cantidadOcupadas() == 3);
    assert(g.estacionar(&extra));
    assert(g.getZonas()[0].getVehiculo() == &extra);   // reutiliza la zona liberada

    // version de solo lectura
    const GestorParqueo& constante = g;
    assert(constante.getZonas()[0].getVehiculo() == &extra);
}

int main() {
    pruebaVehiculoPasajeros();
    pruebaCapacidadesYTipos();
    pruebaZonaParqueo();
    pruebaGestorParqueo();
    std::cout << "test_parqueo_vehiculos: OK" << std::endl;
    return 0;
}
