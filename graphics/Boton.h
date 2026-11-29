#pragma once
#include "ElementoGrafico.h"
#include <string>

// Boton rectangular con texto. Es un ElementoGrafico, igual que todo lo demas:
// hereda de la clase abstracta y define su propio dibujar() y contiene().
class Boton : public ElementoGrafico {
public:
    Boton(const std::string& texto, sf::FloatRect area, sf::Color color);

    void dibujar(sf::RenderTarget& destino) const override;
    bool contiene(sf::Vector2f punto) const override;

    // El menu lo activa cuando el mouse esta encima del boton.
    void setResaltado(bool activo);

private:
    std::string texto;
    sf::FloatRect area;
    sf::Color color;
    bool resaltado = false;
};
