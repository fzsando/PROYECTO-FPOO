#pragma once
#include "ElementoGrafico.h"
#include "DatosGraficos.h"
#include <memory>

// Clase ABSTRACTA para dibujar cualquier vehiculo.
//
// dibujar() tiene los pasos comunes a todos los vehiculos (sombra, resaltado,
// flecha de direccion y numero), pero deja un paso sin definir:
// dibujarCarroceria(). Carro y Bus lo implementan cada uno a su manera.
// (Este patron se llama "metodo plantilla").
//
// Las hijas dibujan siempre como si el vehiculo apuntara HACIA ARRIBA y
// estuviera centrado en (0,0); esta clase se encarga de rotarlo y ubicarlo.
class VehiculoGrafico : public ElementoGrafico {
public:
    VehiculoGrafico(const DatosVehiculo& datos, sf::FloatRect areaOcupada);

    void dibujar(sf::RenderTarget& destino) const override final;
    bool contiene(sf::Vector2f punto) const override;

    int getId() const;
    void setResaltado(bool resaltado);

    // Mueve el dibujo sin cambiar su celda (lo usan las animaciones).
    void setDesplazamiento(sf::Vector2f desplazamiento);

    // Muestra u oculta la etiqueta con cuantos pasajeros caben (en la zona de parqueo
    // no hace falta, porque la zona ya dibuja los asientos).
    void setMostrarCapacidad(bool mostrar);

protected:
    // POLIMORFISMO: cada tipo de vehiculo se ve distinto.
    virtual void dibujarCarroceria(sf::RenderTarget& destino, const sf::RenderStates& estados) const = 0;

    const DatosVehiculo& getDatos() const;
    sf::Color getColor() const;
    float getAncho() const;  // medida corta del vehiculo, en pixeles
    float getLargo() const;  // medida larga del vehiculo, en pixeles

private:
    void dibujarSombra(sf::RenderTarget& destino) const;
    void dibujarResaltado(sf::RenderTarget& destino, const sf::RenderStates& estados) const;
    void dibujarFlecha(sf::RenderTarget& destino, const sf::RenderStates& estados) const;
    void dibujarNumero(sf::RenderTarget& destino) const;
    void dibujarCapacidad(sf::RenderTarget& destino) const;
    sf::Transform transformacion(sf::Vector2f extra = {0.f, 0.f}) const;

    DatosVehiculo datos;
    sf::FloatRect area;
    sf::Vector2f centro;
    float ancho;
    float largo;
    float angulo;
    bool resaltado = false;
    bool mostrarCapacidad = true;
    sf::Vector2f desplazamiento{0.f, 0.f};
};

// FABRICA: el unico lugar que conoce las clases concretas (CarroGrafico, BusGrafico).
// El resto del programa solo maneja punteros a VehiculoGrafico.
std::unique_ptr<VehiculoGrafico> crearVehiculoGrafico(const DatosVehiculo& datos, sf::FloatRect areaOcupada);
