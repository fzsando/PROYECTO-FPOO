#pragma once
#include "VehiculoGrafico.h"

// Carro: carroceria de color con la textura "car_2.png" encima.
class CarroGrafico : public VehiculoGrafico {
public:
    using VehiculoGrafico::VehiculoGrafico;  // usa el mismo constructor del padre

protected:
    void dibujarCarroceria(sf::RenderTarget& destino, const sf::RenderStates& estados) const override;
};
