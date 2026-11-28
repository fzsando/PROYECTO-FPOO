#include "BusGrafico.h"
#include "Colores.h"
#include <algorithm>

void BusGrafico::dibujarCarroceria(sf::RenderTarget& destino, const sf::RenderStates& estados) const {
    float ancho = getAncho();
    float largo = getLargo();
    sf::Color color = getColor();
    sf::Color vidrio(40, 55, 75);

    // Carroceria
    sf::RectangleShape carroceria({ancho, largo});
    carroceria.setOrigin({ancho / 2.f, largo / 2.f});
    carroceria.setFillColor(color);
    carroceria.setOutlineColor(Colores::ajustarBrillo(color, 0.55f));
    carroceria.setOutlineThickness(2.f);
    destino.draw(carroceria, estados);

    // Parabrisas (frente = arriba)
    sf::RectangleShape parabrisas({ancho * 0.8f, largo * 0.07f});
    parabrisas.setOrigin({ancho * 0.4f, 0.f});
    parabrisas.setPosition({0.f, -largo / 2.f + largo * 0.04f});
    parabrisas.setFillColor(vidrio);
    destino.draw(parabrisas, estados);

    // Franja clara en el techo
    sf::RectangleShape techo({ancho * 0.36f, largo * 0.78f});
    techo.setOrigin({ancho * 0.18f, 0.f});
    techo.setPosition({0.f, -largo / 2.f + largo * 0.15f});
    techo.setFillColor(Colores::ajustarBrillo(color, 1.35f));
    destino.draw(techo, estados);

    // Ventanas laterales: mas ventanas mientras mas largo sea el bus
    int ventanas = std::max(3, getDatos().largo * 2);
    float inicio = -largo / 2.f + largo * 0.16f;
    float espacio = (largo * 0.80f) / ventanas;
    sf::RectangleShape ventana({ancho * 0.16f, espacio * 0.7f});
    ventana.setFillColor(vidrio);
    for (int i = 0; i < ventanas; i++) {
        float y = inicio + i * espacio;
        ventana.setPosition({-ancho / 2.f + ancho * 0.06f, y});
        destino.draw(ventana, estados);
        ventana.setPosition({ancho / 2.f - ancho * 0.22f, y});
        destino.draw(ventana, estados);
    }
}
