#pragma once
#include <SFML/Graphics.hpp>

// ABSTRACCION: todo lo que aparece en pantalla es un ElementoGrafico.
// La pantalla no sabe si dibuja un carro, un bus, una zona o un mensaje:
// solo recorre una lista de ElementoGrafico y llama a dibujar().
// Cada clase hija decide COMO se dibuja (POLIMORFISMO).
class ElementoGrafico {
public:
    virtual ~ElementoGrafico() = default;

    // Metodo abstracto puro: cada hija esta obligada a implementarlo.
    virtual void dibujar(sf::RenderTarget& destino) const = 0;

    // Avanza el tiempo (animaciones, mensajes temporales). Por defecto no hace nada.
    virtual void actualizar(float segundos) { (void)segundos; }

    // Indica si un punto (por ejemplo el clic del mouse) cae sobre el elemento.
    virtual bool contiene(sf::Vector2f punto) const { (void)punto; return false; }

    // Un elemento inactivo se elimina de la pantalla (ej: un aviso que ya expiro).
    virtual bool estaActivo() const { return true; }
};
