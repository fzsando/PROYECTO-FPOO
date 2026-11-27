#include "ZonaParqueoGrafica.h"
#include "Colores.h"
#include "Recursos.h"
#include <algorithm>

namespace {
    const float anchoVehiculo = 40.f;
    const float altoPorCelda = 25.f;
}

sf::FloatRect ZonaParqueoGrafica::areaVehiculo(const DatosVehiculo& vehiculo, sf::FloatRect areaZona) {
    float alto = std::min(areaZona.size.y - 12.f, altoPorCelda * std::max(vehiculo.largo, 1));
    return sf::FloatRect({areaZona.position.x + 6.f, areaZona.position.y + (areaZona.size.y - alto) / 2.f},
                         {anchoVehiculo, alto});
}

ZonaParqueoGrafica::ZonaParqueoGrafica(const DatosZona& datos, sf::FloatRect area)
    : datos(datos), area(area) {
    if (datos.ocupada) {
        // En la zona el vehiculo siempre se dibuja vertical, mirando hacia arriba.
        DatosVehiculo estacionado = datos.vehiculo;
        estacionado.direccion = Direccion::Arriba;
        vehiculo = crearVehiculoGrafico(estacionado, areaVehiculo(estacionado, area));
        vehiculo->setMostrarCapacidad(false);  // los asientos ya muestran la capacidad
    }
}

void ZonaParqueoGrafica::dibujar(sf::RenderTarget& destino) const {
    // Fondo del puesto
    sf::RectangleShape puesto(area.size);
    puesto.setPosition(area.position);
    puesto.setFillColor(sf::Color(110, 110, 115));
    puesto.setOutlineColor(datos.ocupada ? Colores::lineaCalle : sf::Color(200, 200, 200, 160));
    puesto.setOutlineThickness(2.f);
    destino.draw(puesto);

    // Numero de la zona en la esquina
    sf::Text etiqueta = Texto::crear("P" + std::to_string(datos.numero), 12, Colores::lineaCalle);
    etiqueta.setPosition({area.position.x + area.size.x - 24.f, area.position.y + 4.f});
    destino.draw(etiqueta);

    if (vehiculo) {
        vehiculo->dibujar(destino);  // llamada polimorfica: Carro o Bus
        dibujarAsientos(destino);
    } else {
        sf::Text libre = Texto::crear("LIBRE", 14, sf::Color(220, 220, 220));
        Texto::centrar(libre, area.getCenter());
        destino.draw(libre);
    }
}

void ZonaParqueoGrafica::dibujarAsientos(sf::RenderTarget& destino) const {
    const DatosVehiculo& v = datos.vehiculo;
    sf::Color color = Colores::desdeNombre(v.color);

    // Asientos en 2 columnas a la derecha del vehiculo
    const float radio = 5.f;
    const float paso = 13.f;
    const float altoDisponible = area.size.y - 42.f;
    int filas = (v.capacidad + 1) / 2;
    float pasoVertical = std::min(paso, altoDisponible / std::max(filas, 1));
    float x0 = area.position.x + 54.f;
    float y0 = area.position.y + 22.f + std::max(0.f, (altoDisponible - filas * pasoVertical) / 2.f);

    sf::CircleShape asiento(radio);
    asiento.setOrigin({radio, radio});
    asiento.setOutlineThickness(1.f);
    for (int i = 0; i < v.capacidad; i++) {
        asiento.setPosition({x0 + (i % 2) * paso + radio, y0 + (i / 2) * pasoVertical + radio});
        bool ocupado = i < v.ocupados;
        asiento.setFillColor(ocupado ? color : sf::Color(80, 80, 85));
        asiento.setOutlineColor(ocupado ? Colores::ajustarBrillo(color, 0.5f) : sf::Color(170, 170, 170));
        destino.draw(asiento);
    }

    sf::Text cuenta = Texto::crear(std::to_string(v.ocupados) + "/" + std::to_string(v.capacidad), 12);
    Texto::centrar(cuenta, {x0 + paso / 2.f + radio, area.position.y + area.size.y - 11.f});
    destino.draw(cuenta);
}
