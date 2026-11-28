#pragma once
#include "ElementoGrafico.h"

// Fondo de la ventana: el marco y los dos "pisos" (zona superior y zona del tablero).
class Fondo : public ElementoGrafico {
public:
    Fondo();
    void dibujar(sf::RenderTarget& destino) const override;

private:
    sf::RectangleShape marco;
    sf::RectangleShape pisoSuperior;
    sf::RectangleShape pisoTablero;
};
