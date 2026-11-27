#include "VehiculoEnMovimiento.h"
#include <algorithm>
#include <cmath>

VehiculoEnMovimiento::VehiculoEnMovimiento(std::unique_ptr<VehiculoGrafico> vehiculo, sf::Vector2f recorrido,
                                           sf::FloatRect recorte, float velocidad)
    : vehiculo(std::move(vehiculo)), recorrido(recorrido), recorte(recorte) {
    float distancia = std::hypot(recorrido.x, recorrido.y);
    duracion = std::max(0.25f, distancia / velocidad);
    this->vehiculo->setResaltado(false);
}

void VehiculoEnMovimiento::actualizar(float segundos) {
    progreso = std::min(1.f, progreso + segundos / duracion);
    // Arranca despacio, acelera y frena suave al final
    float suave = progreso * progreso * (3.f - 2.f * progreso);
    vehiculo->setDesplazamiento(recorrido * suave);
}

bool VehiculoEnMovimiento::estaActivo() const {
    return progreso < 1.f;
}

void VehiculoEnMovimiento::dibujar(sf::RenderTarget& destino) const {
    // Una "camara" que solo muestra el rectangulo de recorte, en su mismo lugar de la ventana.
    sf::Vector2f ventana(destino.getSize());
    sf::View camara(recorte);
    camara.setViewport(sf::FloatRect({recorte.position.x / ventana.x, recorte.position.y / ventana.y},
                                     {recorte.size.x / ventana.x, recorte.size.y / ventana.y}));

    sf::View anterior = destino.getView();
    destino.setView(camara);
    vehiculo->dibujar(destino);
    destino.setView(anterior);
}
