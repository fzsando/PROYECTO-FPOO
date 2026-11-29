// Pruebas unitarias: CicloAbordaje (llenado inicial, abordaje automatico,
// despacho de vehiculos llenos, victoria y bloqueo) y carga de niveles.
#include <cassert>
#include <iostream>
#include "../controlador/CicloAbordaje.h"
#include "../controlador/CargadorNivel.h"
#include "../modelo/Carro.h"
#include "../modelo/Bus.h"

// agrega `cantidad` pasajeros del color a la fila estatica
static void agregar(FilaEstatica& f, const std::string& color, int cantidad) {
    for (int i = 0; i < cantidad; i++) f.agregarPasajero(Pasajero(color));
}

static void pruebaLlenarRotatoria() {
    CicloAbordaje ciclo;

    // mas pasajeros que puestos: la rotatoria se llena y sobran en la estatica
    FilaEstatica e; FilaRotatoria r(5);
    agregar(e, "ROJO", 2); agregar(e, "AZUL", 5);
    ciclo.llenarRotatoria(e, r);
    assert(r.estaLlena());
    assert(e.cantidad() == 2);
    std::vector<std::string> c = r.colores();
    assert(c[0] == "ROJO" && c[1] == "ROJO" && c[2] == "AZUL");   // respeta el orden

    // menos pasajeros que puestos: la estatica queda vacia, la rotatoria a medias
    FilaEstatica e2; FilaRotatoria r2(5);
    agregar(e2, "VERDE", 3);
    ciclo.llenarRotatoria(e2, r2);
    assert(e2.estaVacia());
    assert(r2.getCantidad() == 3 && !r2.estaLlena());

    // estatica vacia: no pasa nada
    FilaEstatica e3; FilaRotatoria r3(4);
    ciclo.llenarRotatoria(e3, r3);
    assert(r3.estaVacia());
}

static void pruebaSinVehiculosNadaSucede() {
    CicloAbordaje ciclo;
    FilaEstatica e; FilaRotatoria r(3); GestorParqueo g;
    agregar(e, "ROJO", 3);
    ciclo.llenarRotatoria(e, r);

    assert(!ciclo.puedeAbordarAlguno(r, g));
    ResultadoAbordaje res = ciclo.ejecutar(e, r, g);
    assert(res.abordaron == 0 && res.giros == 0 && res.despachados.empty());
    assert(r.getPosicionEmbarque() == 0 && r.getCantidad() == 3);
}

static void pruebaLaEstaticaOcupaElPuestoLibre() {
    CicloAbordaje ciclo;
    FilaEstatica e; FilaRotatoria r(3); GestorParqueo g;
    r.agregarPasajero(Pasajero("ROJO"));
    r.agregarPasajero(Pasajero("AZUL"));
    r.agregarPasajero(Pasajero("VERDE"));
    e.agregarPasajero(Pasajero("AMARILLO"));
    e.agregarPasajero(Pasajero("ROJO"));

    Carro rojo(1, "ROJO", 0, 0, 2, 1);
    g.estacionar(&rojo);
    ResultadoAbordaje res = ciclo.ejecutar(e, r, g);

    // sube el ROJO de embarque; el AMARILLO de la estatica ocupa su puesto.
    // El ROJO que sigue en la estatica no entra: no hay puesto libre.
    assert(res.abordaron == 1 && res.giros == 0);
    assert(rojo.getOcupados() == 1 && !rojo.estaLleno());
    std::vector<std::string> c = r.colores();
    assert(c[0] == "AMARILLO" && c[1] == "AZUL" && c[2] == "VERDE");
    assert(e.cantidad() == 1);
    assert(res.despachados.empty() && !g.getZonas()[0].estaLibre());
}

static void pruebaVehiculoLlenoSeVaYLiberaLaZona() {
    CicloAbordaje ciclo;
    FilaEstatica e; FilaRotatoria r(5); GestorParqueo g;
    // como el nivel 1: ROJO 2, AZUL 4, ROJO 2, VERDE 6
    agregar(e, "ROJO", 2); agregar(e, "AZUL", 4); agregar(e, "ROJO", 2); agregar(e, "VERDE", 6);
    ciclo.llenarRotatoria(e, r);

    Carro rojo(1, "ROJO", 0, 0, 4, 1);
    g.estacionar(&rojo);
    ResultadoAbordaje res = ciclo.ejecutar(e, r, g);

    assert(res.abordaron == 4);
    assert(rojo.estaLleno());
    assert(res.despachados.size() == 1 && res.despachados[0] == &rojo);
    assert(g.getZonas()[0].estaLibre());                 // zona liberada
    assert(g.cantidadOcupadas() == 0);
    // no se pierde ningun pasajero: 14 - 4 = 10 siguen esperando
    assert(r.getCantidad() + e.cantidad() == 10);
    for (const std::string& color : r.colores()) assert(color != "ROJO");
}

static void pruebaNivelCompletoGanado() {
    CicloAbordaje ciclo;
    FilaEstatica e; FilaRotatoria r(5); GestorParqueo g;
    agregar(e, "ROJO", 2); agregar(e, "AZUL", 4); agregar(e, "ROJO", 2); agregar(e, "VERDE", 6);
    ciclo.llenarRotatoria(e, r);
    assert(!ciclo.hayVictoria(e, r));

    Carro rojo(1, "ROJO", 0, 0, 4, 1);
    Carro azul(4, "AZUL", 0, 0, 4, 2);
    Bus verde(2, "VERDE", 0, 0, 6, 3);
    g.estacionar(&rojo);
    g.estacionar(&azul);
    g.estacionar(&verde);

    ResultadoAbordaje res = ciclo.ejecutar(e, r, g);
    assert(res.abordaron == 14);
    assert(res.despachados.size() == 3);
    assert(g.cantidadOcupadas() == 0);
    assert(e.estaVacia() && r.estaVacia());
    assert(ciclo.hayVictoria(e, r));
    assert(!ciclo.hayBloqueo(r, g));
}

static void pruebaVehiculosLlegandoDeAUno() {
    CicloAbordaje ciclo;
    FilaEstatica e; FilaRotatoria r(3); GestorParqueo g;
    agregar(e, "ROJO", 2); agregar(e, "AZUL", 2);
    ciclo.llenarRotatoria(e, r);

    // llega solo el carro azul: suben los azules aunque haya rojos primero
    Carro azul(1, "AZUL", 0, 0, 2, 1);
    g.estacionar(&azul);
    ResultadoAbordaje a = ciclo.ejecutar(e, r, g);
    assert(a.abordaron == 2 && a.giros > 0);              // tuvo que girar para encontrarlos
    assert(g.cantidadOcupadas() == 0);
    assert(!ciclo.hayVictoria(e, r));

    // llega despues el carro rojo y termina el nivel
    Carro rojo(1, "ROJO", 0, 0, 2, 2);
    g.estacionar(&rojo);
    ResultadoAbordaje b = ciclo.ejecutar(e, r, g);
    assert(b.abordaron == 2);
    assert(ciclo.hayVictoria(e, r));
}

static void pruebaVehiculoParcialSigueEstacionado() {
    CicloAbordaje ciclo;
    FilaEstatica e; FilaRotatoria r(4); GestorParqueo g;
    agregar(e, "ROJO", 2); agregar(e, "AZUL", 2);
    ciclo.llenarRotatoria(e, r);

    Bus rojo(1, "ROJO", 0, 0, 6, 1);                     // caben 6, solo hay 2 rojos
    g.estacionar(&rojo);
    ResultadoAbordaje res = ciclo.ejecutar(e, r, g);
    assert(res.abordaron == 2 && res.despachados.empty());
    assert(rojo.getOcupados() == 2 && !rojo.estaLleno());
    assert(!g.getZonas()[0].estaLibre());                // sigue ocupando la zona

    // volver a ejecutar sin cambios no hace nada
    ResultadoAbordaje otra = ciclo.ejecutar(e, r, g);
    assert(otra.abordaron == 0 && otra.giros == 0);
}

static void pruebaRotatoriaConHuecosTermina() {
    CicloAbordaje ciclo;
    FilaEstatica e; FilaRotatoria r(4); GestorParqueo g;   // estatica vacia
    r.agregarPasajero(Pasajero("ROJO"));
    r.agregarPasajero(Pasajero("AZUL"));
    r.rotar(); r.sacarPasajeroEnEmbarque();                // hueco en el puesto 1
    r.rotar(); r.rotar();                                  // embarque en el puesto 3 (hueco)
    r.agregarPasajero(Pasajero("VERDE"));                  // VERDE queda en el puesto 3
    r.rotar();                                             // embarque en el puesto 0

    Bus verde(1, "VERDE", 0, 0, 1, 1);
    g.estacionar(&verde);
    ResultadoAbordaje res = ciclo.ejecutar(e, r, g);       // si no termina, la prueba se cuelga
    assert(res.abordaron == 1 && res.giros == 3);
    assert(res.despachados.size() == 1);
}

static void pruebaBloqueo() {
    CicloAbordaje ciclo;
    FilaEstatica e; FilaRotatoria r(3); GestorParqueo g;
    agregar(e, "ROJO", 2);
    ciclo.llenarRotatoria(e, r);

    Carro azul(1, "AZUL", 0, 0, 2, 1), verde(1, "VERDE", 0, 0, 2, 2);
    Carro amarillo(1, "AMARILLO", 0, 0, 2, 3), morado(1, "MORADO", 0, 0, 2, 4);

    g.estacionar(&azul); g.estacionar(&verde); g.estacionar(&amarillo);
    // hay una zona libre: aunque nadie pueda abordar, la partida sigue
    assert(!ciclo.puedeAbordarAlguno(r, g));
    assert(!ciclo.hayBloqueo(r, g));

    // 4 zonas ocupadas y ningun vehiculo es rojo: trafico bloqueado
    g.estacionar(&morado);
    assert(ciclo.hayBloqueo(r, g));
    assert(!ciclo.hayVictoria(e, r));

    // si en una zona esta el rojo, ya no hay bloqueo
    g.liberar(&morado);
    Carro rojo(1, "ROJO", 0, 0, 2, 5);
    g.estacionar(&rojo);
    assert(g.todasOcupadas());
    assert(ciclo.puedeAbordarAlguno(r, g));
    assert(!ciclo.hayBloqueo(r, g));
}

static void pruebaAlCambiarSeLlamaEnCadaPaso() {
    CicloAbordaje ciclo;
    FilaEstatica e; FilaRotatoria r(3); GestorParqueo g;
    agregar(e, "ROJO", 1); agregar(e, "AZUL", 2);
    ciclo.llenarRotatoria(e, r);

    Carro azul(1, "AZUL", 0, 0, 2, 1);
    g.estacionar(&azul);
    int llamadas = 0;
    ResultadoAbordaje res = ciclo.ejecutar(e, r, g, [&llamadas]() { llamadas++; });
    // una vez por giro, por abordaje y por vehiculo despachado
    assert(llamadas == res.giros + res.abordaron + (int)res.despachados.size());
    assert(llamadas > 0);
}

static void pruebaCargarNiveles() {
    CargadorNivel cargador;
    const char* niveles[3] = { "niveles/nivel1.txt", "niveles/nivel2.txt", "niveles/nivel3.txt" };
    int totales[3] = { 14, 14, 16 };

    for (int i = 0; i < 3; i++) {
        Tablero* t = nullptr;
        FilaRotatoria* r = nullptr;
        FilaEstatica e;
        assert(cargador.cargar(niveles[i], nullptr, t, e, r));
        assert(t != nullptr && r != nullptr);
        assert(e.cantidad() == totales[i]);

        // al iniciar, la rotatoria se llena con los primeros pasajeros
        CicloAbordaje ciclo;
        ciclo.llenarRotatoria(e, *r);
        assert(r->estaLlena());
        assert(r->getCantidad() + e.cantidad() == totales[i]);
        delete t;
        delete r;
    }

    // archivo que no existe: error claro, sin crashear
    Tablero* t = nullptr; FilaRotatoria* r = nullptr; FilaEstatica e;
    assert(!cargador.cargar("niveles/no_existe.txt", nullptr, t, e, r));
}

int main() {
    pruebaLlenarRotatoria();
    pruebaSinVehiculosNadaSucede();
    pruebaLaEstaticaOcupaElPuestoLibre();
    pruebaVehiculoLlenoSeVaYLiberaLaZona();
    pruebaNivelCompletoGanado();
    pruebaVehiculosLlegandoDeAUno();
    pruebaVehiculoParcialSigueEstacionado();
    pruebaRotatoriaConHuecosTermina();
    pruebaBloqueo();
    pruebaAlCambiarSeLlamaEnCadaPaso();
    pruebaCargarNiveles();
    std::cout << "test_abordaje: OK" << std::endl;
    return 0;
}
