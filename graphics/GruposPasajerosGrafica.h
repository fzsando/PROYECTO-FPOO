#pragma once
#include "ElementoGrafico.h"
#include "DatosGraficos.h"
#include <vector>

// Panel "Faltan por subir": cuantos pasajeros de cada color faltan por abordar.
class GruposPasajerosGrafica : public ElementoGrafico {
public:
    GruposPasajerosGrafica(const std::vector<DatosGrupo>& grupos, sf::FloatRect area);
    void dibujar(sf::RenderTarget& destino) const override;

private:
    std::vector<DatosGrupo> grupos;
    sf::FloatRect area;
};
