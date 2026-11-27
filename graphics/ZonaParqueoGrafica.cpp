#include "ZonaParqueoGrafica.h"
#include "Colores.h"
#include "Recursos.h"
#include <algorithm>

ZonaParqueoGrafica::ZonaParqueoGrafica(const DatosZona& datos, sf::FloatRect area)
    : datos(datos), area(area) {
    if (datos.ocupada) {
        // En la zona el vehiculo siempre se dibuja vertical, mirando hacia arriba.
        DatosVehiculo estacionado = datos.vehiculo;
        estacionado.direccion = Direccion::Arriba;
        float alto = std::min(area.size.y - 16.f, 34.f * std::max(estacionado.largo, 1));
        sf::FloatRect areaVehiculo({area.position.x + 8.f, area.position.y + (area.size.y - alto) / 2.f},
                                   {50.f, alto});
        vehiculo = crearVehiculoGrafico(estacionado, areaVehiculo);
    }
}

void ZonaParqueoGrafica::dibujar(sf::RenderTarget& destino) const {
    // Fondo del puesto
    sf::RectangleShape puesto(area.size);
    puesto.setPosition(area.position);
    puesto.setFillColor(sf::Color(110, 110, 115));
    puesto.setOutlineColor(datos.ocupada ? Colores::lineaCalle : sf::Color(200, 200, 200, 160));
    puesto.setOutlineThickness(3.f);
    destino.draw(puesto);

    // Numero de la zona en la esquina
    sf::Text etiqueta = Texto::crear("P" + std::to_string(datos.numero), 15, Colores::lineaCalle);
    etiqueta.setPosition({area.position.x + area.size.x - 30.f, area.position.y + 5.f});
    destino.draw(etiqueta);

    if (vehiculo) {
        vehiculo->dibujar(destino);  // llamada polimorfica: Carro o Bus
        dibujarAsientos(destino);
    } else {
        sf::Text libre = Texto::crear("LIBRE", 16, sf::Color(220, 220, 220));
        Texto::centrar(libre, area.getCenter());
        destino.draw(libre);
    }
}

void ZonaParqueoGrafica::dibujarAsientos(sf::RenderTarget& destino) const {
    const DatosVehiculo& v = datos.vehiculo;
    sf::Color color = Colores::desdeNombre(v.color);

    // Asientos en 2 columnas a la derecha del vehiculo
    const float radio = 6.f;
    const float paso = 16.f;
    int filas = (v.capacidad + 1) / 2;
    float x0 = area.position.x + 72.f;
    float y0 = area.position.y + 30.f + std::max(0.f, (70.f - filas * paso) / 2.f);
    float pasoVertical = std::min(paso, 70.f / std::max(filas, 1));

    sf::CircleShape asiento(radio);
    asiento.setOrigin({radio, radio});
    asiento.setOutlineThickness(1.5f);
    for (int i = 0; i < v.capacidad; i++) {
        asiento.setPosition({x0 + (i % 2) * paso + radio, y0 + (i / 2) * pasoVertical + radio});
        bool ocupado = i < v.ocupados;
        asiento.setFillColor(ocupado ? color : sf::Color(80, 80, 85));
        asiento.setOutlineColor(ocupado ? Colores::ajustarBrillo(color, 0.5f) : sf::Color(170, 170, 170));
        destino.draw(asiento);
    }

    sf::Text cuenta = Texto::crear(std::to_string(v.ocupados) + "/" + std::to_string(v.capacidad), 13);
    Texto::centrar(cuenta, {x0 + paso / 2.f + radio, area.position.y + area.size.y - 12.f});
    destino.draw(cuenta);
}
