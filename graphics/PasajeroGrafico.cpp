#include "PasajeroGrafico.h"
#include "Colores.h"

PasajeroGrafico::PasajeroGrafico(const std::string& nombreColor, sf::Vector2f centro, float tamano)
    : color(Colores::desdeNombre(nombreColor)), centro(centro), tamano(tamano) {}

void PasajeroGrafico::dibujar(sf::RenderTarget& destino) const {
    sf::Color contorno = Colores::ajustarBrillo(color, 0.5f);

    // Cuerpo: hombros redondeados + torso
    float radioHombros = tamano * 0.42f;
    sf::CircleShape hombros(radioHombros);
    hombros.setOrigin({radioHombros, radioHombros});
    hombros.setPosition({centro.x, centro.y + tamano * 0.30f});
    hombros.setFillColor(color);
    hombros.setOutlineColor(contorno);
    hombros.setOutlineThickness(1.5f);

    sf::RectangleShape torso({radioHombros * 2.f, tamano * 0.30f});
    torso.setOrigin({radioHombros, 0.f});
    torso.setPosition({centro.x, centro.y + tamano * 0.30f});
    torso.setFillColor(color);

    // Cabeza
    float radioCabeza = tamano * 0.26f;
    sf::CircleShape cabeza(radioCabeza);
    cabeza.setOrigin({radioCabeza, radioCabeza});
    cabeza.setPosition({centro.x, centro.y - tamano * 0.28f});
    cabeza.setFillColor(Colores::ajustarBrillo(color, 1.25f));
    cabeza.setOutlineColor(contorno);
    cabeza.setOutlineThickness(1.5f);

    destino.draw(hombros);
    destino.draw(torso);
    destino.draw(cabeza);
}
