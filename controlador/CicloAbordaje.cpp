#include "CicloAbordaje.h"

void CicloAbordaje::llenarRotatoria(FilaEstatica& estatica, FilaRotatoria& rotatoria) const {
    while (!rotatoria.estaLlena() && !estatica.estaVacia()) {
        rotatoria.agregarPasajero(estatica.sacarPrimerPasajero());
    }
}

bool CicloAbordaje::puedeAbordarAlguno(const FilaRotatoria& rotatoria,
                                       const GestorParqueo& parqueo) const {
    for (const std::string& color : rotatoria.colores()) {
        if (parqueo.buscarVehiculoParaColor(color) != nullptr) {
            return true;
        }
    }
    return false;
}

bool CicloAbordaje::hayVictoria(const FilaEstatica& estatica,
                                const FilaRotatoria& rotatoria) const {
    return estatica.estaVacia() && rotatoria.estaVacia();
}

bool CicloAbordaje::hayBloqueo(const FilaRotatoria& rotatoria,
                               const GestorParqueo& parqueo) const {
    return parqueo.todasOcupadas() && !puedeAbordarAlguno(rotatoria, parqueo);
}

ResultadoAbordaje CicloAbordaje::ejecutar(FilaEstatica& estatica, FilaRotatoria& rotatoria,
                                          GestorParqueo& parqueo,
                                          const AlCambiar& alCambiar) const {
    ResultadoAbordaje resultado;

    // Mientras alguien pueda abordar, la rotatoria gira hasta que ese
    // pasajero queda en embarque. Como puedeAbordarAlguno() es cierto, a lo
    // sumo hay capacidad giros: el ciclo siempre termina. Si nadie puede
    // abordar no se gira (una vuelta completa dejaria la fila igual).
    while (puedeAbordarAlguno(rotatoria, parqueo)) {
        Vehiculo* vehiculo = parqueo.buscarVehiculoParaColor(
            rotatoria.pasajeroEnEmbarque().getColor());

        while (vehiculo == nullptr) {
            rotatoria.rotar();
            resultado.giros++;
            if (alCambiar) alCambiar();
            vehiculo = parqueo.buscarVehiculoParaColor(
                rotatoria.pasajeroEnEmbarque().getColor());
        }

        // aborda el pasajero y el primero de la estatica ocupa el puesto libre
        Pasajero pasajero = rotatoria.sacarPasajeroEnEmbarque();
        vehiculo->subirPasajeros(pasajero);
        resultado.abordaron++;
        if (!estatica.estaVacia()) {
            rotatoria.agregarPasajero(estatica.sacarPrimerPasajero());
        }
        if (alCambiar) alCambiar();

        // vehiculo lleno: deja la zona libre
        if (vehiculo->estaLleno()) {
            parqueo.liberar(vehiculo);
            resultado.despachados.push_back(vehiculo);
            if (alCambiar) alCambiar();
        }
    }

    return resultado;
}
