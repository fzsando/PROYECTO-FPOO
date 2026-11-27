#pragma once
#include "ElementoGrafico.h"
#include "DatosGraficos.h"
#include <memory>
#include <string>

// La parte grafica NO decide cuando un movimiento es invalido o cuando se
// pierde: eso lo decide la logica (Controlador). La vista solo MUESTRA el
// mensaje que le piden, con el estilo que corresponde a su tipo.
//
// Jerarquia:
//   Mensaje (abstracta)
//    |- MensajeAviso            banner temporal (ej: "Movimiento no permitido")
//    |- MensajeFinal (abstracta) pantalla que tapa el juego
//         |- MensajeVictoria
//         |- MensajeDerrota

class Mensaje : public ElementoGrafico {
public:
    explicit Mensaje(const std::string& texto);
    virtual bool terminaPartida() const = 0;

protected:
    std::string texto;
};

class MensajeAviso : public Mensaje {
public:
    explicit MensajeAviso(const std::string& texto, float duracionSegundos = 2.5f);

    void dibujar(sf::RenderTarget& destino) const override;
    void actualizar(float segundos) override;
    bool estaActivo() const override;
    bool terminaPartida() const override { return false; }

private:
    float tiempoRestante;
};

class MensajeFinal : public Mensaje {
public:
    using Mensaje::Mensaje;

    void dibujar(sf::RenderTarget& destino) const override;
    void actualizar(float segundos) override;
    bool terminaPartida() const override { return true; }

protected:
    // Cada final define su titulo y su color (POLIMORFISMO).
    virtual std::string titulo() const = 0;
    virtual sf::Color colorPrincipal() const = 0;

private:
    float tiempo = 0.f;  // para una pequena animacion del titulo
};

class MensajeVictoria : public MensajeFinal {
public:
    using MensajeFinal::MensajeFinal;

protected:
    std::string titulo() const override { return "¡GANASTE!"; }
    sf::Color colorPrincipal() const override { return sf::Color(46, 160, 67); }
};

class MensajeDerrota : public MensajeFinal {
public:
    using MensajeFinal::MensajeFinal;

protected:
    std::string titulo() const override { return "PERDISTE"; }
    sf::Color colorPrincipal() const override { return sf::Color(200, 45, 45); }
};

// FABRICA: crea el mensaje adecuado segun su tipo.
std::unique_ptr<Mensaje> crearMensaje(TipoMensaje tipo, const std::string& texto);
