#include "TableroGrafico.h"
#include "Colores.h"
#include "Medidas.h"
#include <algorithm>

TableroGrafico::TableroGrafico(int filas, int columnas, sf::FloatRect area)
    : filas(std::max(filas, 1)), columnas(std::max(columnas, 1)) {
    // La celda mas grande posible que deje entrar todo el tablero en el area.
    tamanoCelda = std::min({area.size.x / this->columnas, area.size.y / this->filas, Medidas::celdaMaxima});
    sf::Vector2f tamanoTotal{tamanoCelda * this->columnas, tamanoCelda * this->filas};
    origen = area.position + (area.size - tamanoTotal) / 2.f;
}

sf::FloatRect TableroGrafico::rectanguloCeldas(int x, int y, int ancho, int alto) const {
    return sf::FloatRect({origen.x + x * tamanoCelda, origen.y + y * tamanoCelda},
                         {ancho * tamanoCelda, alto * tamanoCelda});
}

sf::FloatRect TableroGrafico::getArea() const {
    return rectanguloCeldas(0, 0, columnas, filas);
}

float TableroGrafico::getTamanoCelda() const {
    return tamanoCelda;
}

void TableroGrafico::dibujar(sf::RenderTarget& destino) const {
    // Borde exterior (la "acera")
    sf::RectangleShape borde({tamanoCelda * columnas, tamanoCelda * filas});
    borde.setPosition(origen);
    borde.setFillColor(sf::Color::Transparent);
    borde.setOutlineColor(Colores::lineaCalle);
    borde.setOutlineThickness(3.f);
    destino.draw(borde);

    // Celdas en patron de ajedrez muy suave
    sf::RectangleShape celda({tamanoCelda - 2.f, tamanoCelda - 2.f});
    for (int fila = 0; fila < filas; fila++) {
        for (int columna = 0; columna < columnas; columna++) {
            celda.setPosition({origen.x + columna * tamanoCelda + 1.f, origen.y + fila * tamanoCelda + 1.f});
            celda.setFillColor((fila + columna) % 2 == 0 ? Colores::celdaClara : Colores::celdaOscura);
            destino.draw(celda);
        }
    }
}
