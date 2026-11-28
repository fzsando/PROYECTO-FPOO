#pragma once
#include "ElementoGrafico.h"
#include "DatosGraficos.h"
#include "VehiculoGrafico.h"
#include <memory>

// Una de las 4 zonas de parqueo. Si esta ocupada, dibuja el vehiculo
// (sea carro o bus, le da igual: usa un VehiculoGrafico) y sus asientos.
class ZonaParqueoGrafica : public ElementoGrafico {
public:
    ZonaParqueoGrafica(const DatosZona& datos, sf::FloatRect area);
    void dibujar(sf::RenderTarget& destino) const override;

    // Rectangulo donde se dibuja un vehiculo estacionado dentro de una zona.
    // (Tambien lo usa la animacion del vehiculo que se va de la zona.)
    static sf::FloatRect areaVehiculo(const DatosVehiculo& vehiculo, sf::FloatRect areaZona);

private:
    void dibujarAsientos(sf::RenderTarget& destino) const;

    DatosZona datos;
    sf::FloatRect area;
    std::unique_ptr<VehiculoGrafico> vehiculo;  // nullptr si esta libre
};
