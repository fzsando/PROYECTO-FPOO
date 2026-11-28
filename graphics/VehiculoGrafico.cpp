#include "VehiculoGrafico.h"
#include "CarroGrafico.h"
#include "BusGrafico.h"
#include "Colores.h"
#include "PasajeroGrafico.h"
#include "Recursos.h"
#include <algorithm>

namespace {
    float anguloDe(Direccion direccion) {
        switch (direccion) {
            case Direccion::Derecha:   return 90.f;
            case Direccion::Abajo:     return 180.f;
            case Direccion::Izquierda: return 270.f;
            default:                   return 0.f;
        }
    }
}

VehiculoGrafico::VehiculoGrafico(const DatosVehiculo& datos, sf::FloatRect areaOcupada)
    : datos(datos), area(areaOcupada) {
    float ladoCorto = std::min(area.size.x, area.size.y);
    float ladoLargo = std::max(area.size.x, area.size.y);
    ancho = ladoCorto * 0.76f;
    largo = ladoLargo - ladoCorto * 0.20f;
    centro = area.position + area.size / 2.f;
    angulo = anguloDe(datos.direccion);
}

sf::Transform VehiculoGrafico::transformacion(sf::Vector2f extra) const {
    sf::Transform t;
    t.translate(centro + desplazamiento + extra);
    t.rotate(sf::degrees(angulo));
    return t;
}

void VehiculoGrafico::dibujar(sf::RenderTarget& destino) const {
    sf::RenderStates estados(transformacion());

    dibujarSombra(destino);
    if (resaltado)
        dibujarResaltado(destino, estados);
    dibujarCarroceria(destino, estados);  // <- llamada polimorfica
    dibujarFlecha(destino, estados);
    dibujarNumero(destino);
    if (mostrarCapacidad)
        dibujarCapacidad(destino);
}

void VehiculoGrafico::dibujarSombra(sf::RenderTarget& destino) const {
    sf::RectangleShape sombra({ancho, largo});
    sombra.setOrigin({ancho / 2.f, largo / 2.f});
    sombra.setFillColor(sf::Color(0, 0, 0, 70));
    destino.draw(sombra, sf::RenderStates(transformacion({4.f, 5.f})));
}

void VehiculoGrafico::dibujarResaltado(sf::RenderTarget& destino, const sf::RenderStates& estados) const {
    sf::RectangleShape halo({ancho + 10.f, largo + 10.f});
    halo.setOrigin({(ancho + 10.f) / 2.f, (largo + 10.f) / 2.f});
    halo.setFillColor(sf::Color(255, 215, 0, 90));
    halo.setOutlineColor(Colores::resaltado);
    halo.setOutlineThickness(3.f);
    destino.draw(halo, estados);
}

void VehiculoGrafico::dibujarFlecha(sf::RenderTarget& destino, const sf::RenderStates& estados) const {
    // Flecha cerca del frente (arriba en coordenadas locales): indica hacia donde sale.
    float tam = ancho * 0.22f;
    float yPunta = -largo / 2.f + ancho * 0.12f;
    sf::ConvexShape flecha(3);
    flecha.setPoint(0, {0.f, yPunta});
    flecha.setPoint(1, {-tam, yPunta + tam * 1.2f});
    flecha.setPoint(2, {tam, yPunta + tam * 1.2f});
    flecha.setFillColor(sf::Color(255, 255, 255, 220));
    flecha.setOutlineColor(sf::Color(0, 0, 0, 120));
    flecha.setOutlineThickness(1.f);
    destino.draw(flecha, estados);
}

void VehiculoGrafico::dibujarNumero(sf::RenderTarget& destino) const {
    // El numero NO se rota, para que siempre se lea derecho.
    float radio = std::max(11.f, ancho * 0.26f);
    sf::CircleShape placa(radio);
    placa.setOrigin({radio, radio});
    placa.setPosition(centro + desplazamiento);
    placa.setFillColor(sf::Color(255, 255, 255, 235));
    placa.setOutlineColor(Colores::textoOscuro);
    placa.setOutlineThickness(2.f);
    destino.draw(placa);

    sf::Text numero = Texto::crear(std::to_string(datos.id), static_cast<unsigned>(radio * 1.15f), Colores::textoOscuro);
    Texto::centrar(numero, centro + desplazamiento);
    destino.draw(numero);
}

void VehiculoGrafico::dibujarCapacidad(sf::RenderTarget& destino) const {
    // Etiqueta en la parte trasera del vehiculo: icono de persona + cuantos caben.
    sf::Vector2f trasera = transformacion().transformPoint({0.f, largo / 2.f - ancho * 0.30f});

    sf::Vector2f tamano{34.f, 18.f};
    sf::RectangleShape fondo(tamano);
    fondo.setOrigin(tamano / 2.f);
    fondo.setPosition(trasera);
    fondo.setFillColor(sf::Color(30, 30, 30, 200));
    fondo.setOutlineColor(sf::Color(255, 255, 255, 160));
    fondo.setOutlineThickness(1.f);
    destino.draw(fondo);

    PasajeroGrafico icono("BLANCO", {trasera.x - 8.f, trasera.y - 1.f}, 11.f);
    icono.dibujar(destino);

    sf::Text cantidad = Texto::crear(std::to_string(datos.capacidad), 12);
    Texto::centrar(cantidad, {trasera.x + 7.f, trasera.y});
    destino.draw(cantidad);
}

bool VehiculoGrafico::contiene(sf::Vector2f punto) const {
    return area.contains(punto);
}

int VehiculoGrafico::getId() const { return datos.id; }
void VehiculoGrafico::setResaltado(bool valor) { resaltado = valor; }
void VehiculoGrafico::setDesplazamiento(sf::Vector2f valor) { desplazamiento = valor; }
void VehiculoGrafico::setMostrarCapacidad(bool valor) { mostrarCapacidad = valor; }
const DatosVehiculo& VehiculoGrafico::getDatos() const { return datos; }
sf::Color VehiculoGrafico::getColor() const { return Colores::desdeNombre(datos.color); }
float VehiculoGrafico::getAncho() const { return ancho; }
float VehiculoGrafico::getLargo() const { return largo; }

std::unique_ptr<VehiculoGrafico> crearVehiculoGrafico(const DatosVehiculo& datos, sf::FloatRect areaOcupada) {
    switch (datos.tipo) {
        case TipoVehiculo::Bus:
            return std::make_unique<BusGrafico>(datos, areaOcupada);
        case TipoVehiculo::Carro:
        default:
            return std::make_unique<CarroGrafico>(datos, areaOcupada);
    }
}
