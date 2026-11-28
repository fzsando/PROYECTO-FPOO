#pragma once
#include "VehiculoGrafico.h"

// Bus: carroceria larga con franja en el techo y una fila de ventanas por lado.
class BusGrafico : public VehiculoGrafico {
public:
    using VehiculoGrafico::VehiculoGrafico;

protected:
    void dibujarCarroceria(sf::RenderTarget& destino, const sf::RenderStates& estados) const override;
};
