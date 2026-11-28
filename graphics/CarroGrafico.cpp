#include "CarroGrafico.h"
#include "Colores.h"
#include "Recursos.h"

void CarroGrafico::dibujarCarroceria(sf::RenderTarget& destino, const sf::RenderStates& estados) const {
    float ancho = getAncho();
    float largo = getLargo();
    sf::Color color = getColor();

    // Carroceria
    sf::RectangleShape carroceria({ancho, largo});
    carroceria.setOrigin({ancho / 2.f, largo / 2.f});
    carroceria.setFillColor(color);
    carroceria.setOutlineColor(Colores::ajustarBrillo(color, 0.55f));
    carroceria.setOutlineThickness(2.f);
    destino.draw(carroceria, estados);

    // Detalles de la textura (ventanas, techo) encima del color, semitransparente
    sf::RectangleShape detalles({ancho, largo});
    detalles.setOrigin({ancho / 2.f, largo / 2.f});
    detalles.setTexture(&Recursos::textura("car_2.png"));
    detalles.setFillColor(sf::Color(255, 255, 255, 120));
    destino.draw(detalles, estados);

    // Faros delanteros
    sf::RectangleShape faro({ancho * 0.18f, largo * 0.04f});
    faro.setFillColor(sf::Color(255, 250, 200));
    faro.setPosition({-ancho / 2.f + ancho * 0.08f, -largo / 2.f + 2.f});
    destino.draw(faro, estados);
    faro.setPosition({ancho / 2.f - ancho * 0.26f, -largo / 2.f + 2.f});
    destino.draw(faro, estados);
}
