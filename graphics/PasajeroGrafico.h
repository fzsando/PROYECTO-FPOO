#pragma once
#include "ElementoGrafico.h"
#include <string>

// Muñequito de un pasajero, pintado con su color.
class PasajeroGrafico : public ElementoGrafico {
public:
    PasajeroGrafico(const std::string& color, sf::Vector2f centro, float tamano);
    void dibujar(sf::RenderTarget& destino) const override;

private:
    sf::Color color;
    sf::Vector2f centro;
    float tamano;
};
