#include "Boton.h"
#include "Colores.h"
#include "Recursos.h"

Boton::Boton(const std::string& texto, sf::FloatRect area, sf::Color color)
    : texto(texto), area(area), color(color) {}

bool Boton::contiene(sf::Vector2f punto) const {
    return area.contains(punto);
}

void Boton::setResaltado(bool activo) {
    resaltado = activo;
}

void Boton::dibujar(sf::RenderTarget& destino) const {
    sf::RectangleShape caja(area.size);
    caja.setPosition(area.position);
    caja.setFillColor(resaltado ? Colores::ajustarBrillo(color, 1.25f) : color);
    caja.setOutlineColor(resaltado ? Colores::resaltado : Colores::ajustarBrillo(color, 0.5f));
    caja.setOutlineThickness(4.f);
    destino.draw(caja);

    sf::Text t = Texto::crear(texto, 26);
    Texto::centrar(t, area.position + area.size / 2.f);
    destino.draw(t);
}
