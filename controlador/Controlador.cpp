#include "Controlador.h"
#include <algorithm>

Controlador::Controlador(IVista* v) : vista(v) {
    tablero = nullptr;
    filaRotatoria = nullptr;
    nivelActual = 0;
    rutasNiveles = {
        "niveles/nivel1.txt",
        "niveles/nivel2.txt",
        "niveles/nivel3.txt"
    };
}

Controlador::~Controlador() {
    limpiarNivel();
}

void Controlador::limpiarNivel() {
    ZonaParqueo* zonas = parqueo.getZonas();
    for (int i = 0; i < GestorParqueo::NUM_ZONAS; i++) {
        if (!zonas[i].estaLibre()) {
            Vehiculo* v = zonas[i].getVehiculo();
            parqueo.liberar(v);
            delete v;
        }
    }
    if (tablero != nullptr) {
        delete tablero;
        tablero = nullptr;
    }
    if (filaRotatoria != nullptr) {
        delete filaRotatoria;
        filaRotatoria = nullptr;
    }
    while (!filaEstatica.estaVacia()) {
        filaEstatica.sacarPrimerPasajero();
    }
}

void Controlador::refrescarVista() {
    if (vista == nullptr || tablero == nullptr || filaRotatoria == nullptr) return;
    vista->mostrarTablero(*tablero);
    vista->mostrarZonas(parqueo.getZonas());
    vista->mostrarFilas(filaEstatica, *filaRotatoria);
    vista->actualizarPantalla();
}

void Controlador::iniciarJuego(int nivelInicial) {
    int indiceInicio = std::max(0, nivelInicial - 1);

    for (int i = indiceInicio; i < static_cast<int>(rutasNiveles.size()); i++) {
        if (!vista->estaActiva()) break;

        nivelActual = i + 1;
        limpiarNivel();
        vista->reiniciarNivel();

        bool gano = jugarNivel(rutasNiveles[i]);
        if (!gano) {
            break;
        }
    }
}

bool Controlador::jugarNivel(const std::string& rutaNivel) {
    bool exito = cargador.cargar(rutaNivel, vista, tablero, filaEstatica, filaRotatoria);
    if (!exito || tablero == nullptr || filaRotatoria == nullptr) {
        vista->mostrarMensaje("no se pudo cargar " + rutaNivel);
        return false;
    }

    ciclo.llenarRotatoria(filaEstatica, *filaRotatoria);
    refrescarVista();
    vista->mostrarMensaje("nivel " + std::to_string(nivelActual) + " iniciado");

    while (vista->estaActiva()) {
        int idSeleccionado = vista->pedirSeleccion();
        if (idSeleccionado < 0) {
            return false;
        }

        procesarSeleccion(idSeleccionado);

        if (hayVictoria()) {
            if (nivelActual < static_cast<int>(rutasNiveles.size())) {
                vista->mostrarMensaje("nivel " + std::to_string(nivelActual) + " completado, siguiente nivel...");
                vista->pausar(1.5f);
            } else {
                vista->mostrarVictoria("completaste todos los niveles");
            }
            return true;
        }

        if (hayDerrota()) {
            vista->mostrarDerrota("trafico bloqueado, zonas llenas");
            return false;
        }
    }
    return false;
}

void Controlador::procesarSeleccion(int id) {
    if (!moverVehiculo(id)) {
        return;
    }

    // 1. anima desplazamiento o salida del tablero hacia la zona
    refrescarVista();

    // 2. ejecuta abordaje paso a paso y libera vehiculos llenos
    cicloAbordaje();
    refrescarVista();
}

bool Controlador::moverVehiculo(int id) {
    if (tablero == nullptr) return false;

    // 0 = no existe, 1 = bloqueado, 2 = se detuvo antes de chocar,
    // 3 = sin zona libre, 4 = salio del tablero y se estaciona
    Vehiculo* saliente = nullptr;
    int estadoMov = tablero->moverVehiculo(id, parqueo.hayZonaLibre(), saliente);

    if (estadoMov == 0) {
        vista->mostrarMensaje("el vehiculo " + std::to_string(id) + " no existe");
        return false;
    }
    if (estadoMov == 1) {
        vista->mostrarMensaje("movimiento no permitido: hay un vehiculo en el camino");
        return false;
    }
    if (estadoMov == 3) {
        vista->mostrarMensaje("no hay zonas libres: el vehiculo no puede salir");
        return false;
    }
    if (estadoMov == 2) {
        vista->mostrarMensaje("el vehiculo " + std::to_string(id) + " se detuvo antes de chocar");
        return true;
    }
    if (estadoMov == 4 && saliente != nullptr && parqueo.estacionar(saliente)) {
        vista->mostrarMensaje("vehiculo " + std::to_string(id) + " estacionado");
        return true;
    }
    return false;
}

void Controlador::cicloAbordaje() {
    if (filaRotatoria == nullptr) return;

    ResultadoAbordaje r = ciclo.ejecutar(filaEstatica, *filaRotatoria, parqueo, [this]() {
        refrescarVista();
        vista->pausar(0.25f);
    });

    if (r.abordaron > 0) {
        vista->mostrarMensaje("abordaron " + std::to_string(r.abordaron) + " pasajeros");
    }

    for (Vehiculo* v : r.despachados) {
        delete v;
    }
}

bool Controlador::hayVictoria() {
    if (filaRotatoria == nullptr) return false;
    return ciclo.hayVictoria(filaEstatica, *filaRotatoria);
}

bool Controlador::hayDerrota() {
    if (filaRotatoria == nullptr || tablero == nullptr) return false;
    if (ciclo.hayBloqueo(*filaRotatoria, parqueo)) {
        return true;
    }
    if (!ciclo.puedeAbordarAlguno(*filaRotatoria, parqueo) && !tablero->tieneSalidaPosible()) {
        return true;
    }
    return false;
}