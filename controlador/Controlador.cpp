#include "Controlador.h"

Controlador::Controlador(IVista* v) : vista(v) {
    tablero = nullptr;
    filaRotatoria = nullptr;
    nivelActual = 0;
    rutasNiveles = {
        "niveles/nivel1.txt",
        "niveles/nivel2.txt",
        "niveles/nivel3.txt"
    };
    for (int i = 0; i < 4; i++) {
        zonas[i] = ZonaParqueo(i + 1);
    }
}

Controlador::~Controlador() {
    limpiarNivel();
}

void Controlador::limpiarNivel() {
    for (int i = 0; i < 4; i++) {
        if (!zonas[i].estaLibre()) {
            delete zonas[i].getVehiculo();
            zonas[i].liberar();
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

void Controlador::llenarRotatoriaDesdeEstatica() {
    if (filaRotatoria == nullptr) return;
    while (!filaRotatoria->estaLlena() && !filaEstatica.estaVacia()) {
        Pasajero siguiente = filaEstatica.sacarPrimerPasajero();
        filaRotatoria->agregarPasajero(siguiente);
    }
}

void Controlador::refrescarVista() {
    if (vista == nullptr || tablero == nullptr || filaRotatoria == nullptr) return;
    vista->mostrarTablero(*tablero);
    vista->mostrarZonas(zonas);
    vista->mostrarFilas(filaEstatica, *filaRotatoria);
    vista->actualizarPantalla();
}

int Controlador::buscarZonaLibre() {
    for (int i = 0; i < 4; i++) {
        if (zonas[i].estaLibre()) return i;
    }
    return -1;
}

void Controlador::iniciarJuego() {
    for (int i = 0; i < static_cast<int>(rutasNiveles.size()); i++) {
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
    if (!exito) {
        vista->mostrarMensaje("no se pudo cargar " + rutaNivel);
        return false;
    }

    llenarRotatoriaDesdeEstatica();
    refrescarVista();
    vista->mostrarMensaje("nivel " + std::to_string(nivelActual) + " iniciado");

    while (vista->estaActiva()) {
        int idSeleccionado = vista->pedirSeleccion();
        if (idSeleccionado < 0) {
            return false; // ventana cerrada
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

    // 2. ejecuta abordaje y muestra el llenado de asientos
    cicloAbordaje();
    refrescarVista();
    vista->pausar(0.4f);

    // 3. libera vehiculos llenos y anima su salida de la zona
    liberarZonasLlenas();
    refrescarVista();
}

bool Controlador::moverVehiculo(int id) {
    if (tablero == nullptr) return false;

    // se conecta con el movimiento en Tablero:
    // 0 = no existe, 1 = bloqueado, 2 = se detuvo antes de chocar,
    // 3 = sin zona libre, 4 = salio del tablero y se estaciona
    Vehiculo* saliente = nullptr;
    int zonaLibre = buscarZonaLibre();
    int estadoMov = tablero->moverVehiculo(id, zonaLibre != -1, saliente);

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
    if (estadoMov == 4 && saliente != nullptr && zonaLibre != -1) {
        zonas[zonaLibre].ocupar(saliente);
        vista->mostrarMensaje("vehiculo " + std::to_string(id) + " estacionado en p" + std::to_string(zonaLibre + 1));
        return true;
    }
    return false;
}

void Controlador::cicloAbordaje() {
    if (filaRotatoria == nullptr || filaRotatoria->estaVacia()) return;

    int intentosSinSubir = 0;
    int maxRotaciones = static_cast<int>(filaRotatoria->getPasajeros().size());

    while (!filaRotatoria->estaVacia() && intentosSinSubir < maxRotaciones) {
        Pasajero actual = filaRotatoria->pasajeroEnEmbarque();
        bool abordo = false;

        for (int i = 0; i < 4; i++) {
            if (!zonas[i].estaLibre()) {
                Vehiculo* v = zonas[i].getVehiculo();
                if (v != nullptr && v->getColor() == actual.getColor() && !v->estaLleno()) {
                    Pasajero p = filaRotatoria->sacarPasajeroEnEmbarque();
                    v->subirPasajeros(p);
                    llenarRotatoriaDesdeEstatica();
                    abordo = true;
                    intentosSinSubir = 0;
                    break;
                }
            }
        }

        if (!abordo) {
            filaRotatoria->rotar();
            intentosSinSubir++;
        }
    }
}

void Controlador::liberarZonasLlenas() {
    for (int i = 0; i < 4; i++) {
        if (!zonas[i].estaLibre()) {
            Vehiculo* v = zonas[i].getVehiculo();
            if (v != nullptr && v->estaLleno()) {
                delete v;
                zonas[i].liberar();
            }
        }
    }
}

bool Controlador::hayVictoria() {
    if (filaRotatoria == nullptr || tablero == nullptr) return false;
    bool filasVacias = filaEstatica.estaVacia() && filaRotatoria->estaVacia();
    bool tableroVacio = tablero->getVehiculos().empty();
    return filasVacias && tableroVacio;
}

bool Controlador::hayDerrota() {
    if (buscarZonaLibre() != -1) return false;
    if (filaRotatoria == nullptr) return false;

    for (Pasajero p : filaRotatoria->getPasajeros()) {
        if (p.getColor().empty()) continue;
        for (int i = 0; i < 4; i++) {
            Vehiculo* v = zonas[i].getVehiculo();
            if (v != nullptr && v->getColor() == p.getColor() && !v->estaLleno()) {
                return false;
            }
        }
    }
    return !hayVictoria();
}