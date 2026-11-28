#include "VistaGrafica.h"
#include "../modelo/Tablero.h"
#include "../modelo/Vehiculo.h"
#include "../modelo/FilaEstatica.h"
#include "../modelo/FilaRotatoria.h"
#include "../modelo/ZonaParqueo.h"
#include <algorithm>
#include <map>

VistaGrafica::VistaGrafica() {
    // ruta base de texturas y fuentes ejecutando desde la raiz del proyecto
    Recursos::setCarpeta("graphics/");
}

void VistaGrafica::reiniciarNivel() {
    estado = EstadoGrafico{};
    coloresNivel.clear();
    pantalla.setAnimaciones(false);
}

void VistaGrafica::registrarColor(const std::string& color) {
    if (color.empty()) return;
    if (std::find(coloresNivel.begin(), coloresNivel.end(), color) == coloresNivel.end()) {
        coloresNivel.push_back(color);
    }
}

void VistaGrafica::mostrarTablero(Tablero& t) {
    estado.filas = t.getFilas();
    estado.columnas = t.getColumnas();
    estado.vehiculos.clear();

    for (Vehiculo* v : t.getVehiculos()) {
        if (v == nullptr) continue;
        DatosVehiculo d;
        d.id = v->getId();
        d.color = v->getColor();
        d.x = static_cast<int>(v->getPositionX());
        d.y = static_cast<int>(v->getPositionY());
        d.direccion = direccionDesdeEntero(v->getOrientacion());
        d.largo = static_cast<int>(v->getLargo());
        d.capacidad = v->getCapacidad();
        d.ocupados = v->getOcupados();
        d.tipo = (d.largo >= 3) ? TipoVehiculo::Bus : TipoVehiculo::Carro;

        registrarColor(d.color);
        estado.vehiculos.push_back(d);
    }
}

void VistaGrafica::mostrarZonas(ZonaParqueo z[]) {
    estado.zonas.clear();
    for (int i = 0; i < 4; i++) {
        DatosZona dz;
        dz.numero = i + 1;
        dz.ocupada = !z[i].estaLibre();

        if (dz.ocupada && z[i].getVehiculo() != nullptr) {
            Vehiculo* v = z[i].getVehiculo();
            dz.vehiculo.id = v->getId();
            dz.vehiculo.color = v->getColor();
            dz.vehiculo.direccion = Direccion::Arriba;
            dz.vehiculo.largo = static_cast<int>(v->getLargo());
            dz.vehiculo.capacidad = v->getCapacidad();
            dz.vehiculo.ocupados = v->getOcupados();
            dz.vehiculo.tipo = (dz.vehiculo.largo >= 3) ? TipoVehiculo::Bus : TipoVehiculo::Carro;
            registrarColor(dz.vehiculo.color);
        }
        estado.zonas.push_back(dz);
    }
}

void VistaGrafica::mostrarFilas(FilaEstatica& e, FilaRotatoria& r) {
    estado.filasPasajeros.rotatoria.clear();
    for (Pasajero p : r.getPasajeros()) {
        estado.filasPasajeros.rotatoria.push_back(p.getColor());
        registrarColor(p.getColor());
    }
    estado.filasPasajeros.posicionEmbarque = r.getPosicionEmbarque();
    estado.filasPasajeros.cantidadEstatica = e.cantidad();
}

void VistaGrafica::recalcularGrupos() {
    std::map<std::string, int> faltantes;
    for (const std::string& c : coloresNivel) {
        faltantes[c] = 0;
    }

    // cada asiento libre equivale a un pasajero que falta por subir
    for (const DatosVehiculo& v : estado.vehiculos) {
        faltantes[v.color] += (v.capacidad - v.ocupados);
    }
    for (const DatosZona& z : estado.zonas) {
        if (z.ocupada) {
            faltantes[z.vehiculo.color] += (z.vehiculo.capacidad - z.vehiculo.ocupados);
        }
    }

    estado.grupos.clear();
    for (const std::string& c : coloresNivel) {
        estado.grupos.push_back({c, faltantes[c]});
    }
}

void VistaGrafica::actualizarPantalla() {
    recalcularGrupos();
    pantalla.actualizar(estado);
    pantalla.setAnimaciones(true);
}

void VistaGrafica::pausar(float segundos) {
    pantalla.pausa(segundos);
}

void VistaGrafica::mostrarMensaje(std::string m) {
    pantalla.mostrarMensaje(TipoMensaje::Aviso, m);
}

int VistaGrafica::pedirSeleccion() {
    return pantalla.pedirSeleccion();
}

void VistaGrafica::mostrarVictoria(std::string m) {
    pantalla.mostrarMensaje(TipoMensaje::Victoria, m);
    pantalla.esperarCierre();
}

void VistaGrafica::mostrarDerrota(std::string m) {
    pantalla.mostrarMensaje(TipoMensaje::Derrota, m);
    pantalla.esperarCierre();
}

bool VistaGrafica::estaActiva() const {
    return pantalla.estaAbierta();
}