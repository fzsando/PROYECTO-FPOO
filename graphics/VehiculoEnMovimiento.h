#pragma once
#include "ElementoGrafico.h"
#include "VehiculoGrafico.h"
#include <memory>

// Animacion: desliza un vehiculo en LINEA RECTA un recorrido dado.
//
// Se dibuja "recortado" dentro de un rectangulo: al salir del tablero (o de la
// zona de parqueo) el vehiculo desaparece por el borde, como si saliera de la calle.
//
// Es un ElementoGrafico mas, asi que PantallaJuego lo dibuja y lo actualiza
// igual que a cualquier otro elemento (POLIMORFISMO).
class VehiculoEnMovimiento : public ElementoGrafico {
public:
    VehiculoEnMovimiento(std::unique_ptr<VehiculoGrafico> vehiculo, sf::Vector2f recorrido,
                         sf::FloatRect recorte, float velocidad);

    void dibujar(sf::RenderTarget& destino) const override;
    void actualizar(float segundos) override;
    bool estaActivo() const override;  // false cuando termino el recorrido

private:
    std::unique_ptr<VehiculoGrafico> vehiculo;
    sf::Vector2f recorrido;
    sf::FloatRect recorte;
    float duracion;
    float progreso = 0.f;  // de 0 a 1
};
