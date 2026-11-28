#pragma once
#include "ElementoGrafico.h"

// Cuadricula del tablero. Ademas sabe convertir una celda (x, y) a pixeles,
// para que los vehiculos se dibujen en el lugar correcto.
class TableroGrafico : public ElementoGrafico {
public:
    TableroGrafico(int filas, int columnas, sf::FloatRect areaDisponible);

    void dibujar(sf::RenderTarget& destino) const override;

    // Rectangulo en pixeles que ocupa un bloque de celdas.
    sf::FloatRect rectanguloCeldas(int x, int y, int ancho, int alto) const;
    sf::FloatRect getArea() const;  // rectangulo de todo el tablero
    float getTamanoCelda() const;

private:
    int filas;
    int columnas;
    float tamanoCelda;
    sf::Vector2f origen;  // esquina superior izquierda de la celda (0,0)
};
