#include "Fondo.h"
#include "Colores.h"
#include "Medidas.h"

Fondo::Fondo() {
    marco.setSize({static_cast<float>(Medidas::anchoVentana), static_cast<float>(Medidas::altoVentana)});
    marco.setFillColor(Colores::fondoVentana);

    pisoSuperior.setPosition({15.f, 10.f});
    pisoSuperior.setSize({570.f, 210.f});
    pisoSuperior.setFillColor(Colores::pisoSuperior);
    pisoSuperior.setOutlineColor(Colores::borde);
    pisoSuperior.setOutlineThickness(4.f);

    pisoTablero.setPosition({15.f, 226.f});
    pisoTablero.setSize({570.f, Medidas::altoVentana - 236.f});
    pisoTablero.setFillColor(Colores::pisoTablero);
    pisoTablero.setOutlineColor(Colores::borde);
    pisoTablero.setOutlineThickness(4.f);
}

void Fondo::dibujar(sf::RenderTarget& destino) const {
    destino.draw(marco);
    destino.draw(pisoSuperior);
    destino.draw(pisoTablero);
}
