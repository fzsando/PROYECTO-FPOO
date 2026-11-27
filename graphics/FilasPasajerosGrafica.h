#pragma once
#include "ElementoGrafico.h"
#include "DatosGraficos.h"
#include "PasajeroGrafico.h"
#include <vector>

// Fila rotatoria (con el puesto de embarque resaltado) y el contador de la fila estatica.
class FilasPasajerosGrafica : public ElementoGrafico {
public:
    FilasPasajerosGrafica(const DatosFilas& datos, sf::FloatRect area);
    void dibujar(sf::RenderTarget& destino) const override;

private:
    sf::Vector2f centroPuesto(int indice) const;

    DatosFilas datos;
    sf::FloatRect area;
    float radioPuesto;
    float separacion;
    std::vector<PasajeroGrafico> pasajeros;
};
