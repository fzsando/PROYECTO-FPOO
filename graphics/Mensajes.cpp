#include "Mensajes.h"
#include "Colores.h"
#include "Medidas.h"
#include "Recursos.h"
#include <algorithm>
#include <cmath>

Mensaje::Mensaje(const std::string& texto) : texto(texto) {}

// ---------------- MensajeAviso ----------------

MensajeAviso::MensajeAviso(const std::string& texto, float duracionSegundos)
    : Mensaje(texto), tiempoRestante(duracionSegundos) {}

void MensajeAviso::actualizar(float segundos) {
    tiempoRestante -= segundos;
}

bool MensajeAviso::estaActivo() const {
    return tiempoRestante > 0.f;
}

void MensajeAviso::dibujar(sf::RenderTarget& destino) const {
    // Se desvanece durante el ultimo medio segundo
    float opacidad = std::clamp(tiempoRestante / 0.5f, 0.f, 1.f);
    auto alfa = [opacidad](int a) { return static_cast<std::uint8_t>(a * opacidad); };

    sf::Vector2f tamano{500.f, 54.f};
    sf::Vector2f posicion{(Medidas::anchoVentana - tamano.x) / 2.f,
                          Medidas::areaTablero.position.y + Medidas::areaTablero.size.y - tamano.y - 12.f};

    sf::RectangleShape banner(tamano);
    banner.setPosition(posicion);
    banner.setFillColor(sf::Color(250, 190, 40, alfa(240)));
    banner.setOutlineColor(sf::Color(120, 80, 0, alfa(255)));
    banner.setOutlineThickness(3.f);
    destino.draw(banner);

    sf::Text t = Texto::crear(texto, 20, sf::Color(50, 35, 0, alfa(255)));
    Texto::centrar(t, posicion + tamano / 2.f);
    destino.draw(t);
}

// ---------------- MensajeFinal ----------------

void MensajeFinal::actualizar(float segundos) {
    tiempo += segundos;
}

void MensajeFinal::dibujar(sf::RenderTarget& destino) const {
    sf::Vector2f ventana{static_cast<float>(Medidas::anchoVentana), static_cast<float>(Medidas::altoVentana)};

    // Oscurece todo el juego
    sf::RectangleShape velo(ventana);
    velo.setFillColor(sf::Color(0, 0, 0, 150));
    destino.draw(velo);

    // Tarjeta central
    sf::Vector2f tamano{460.f, 260.f};
    sf::Vector2f posicion = (ventana - tamano) / 2.f;
    sf::RectangleShape tarjeta(tamano);
    tarjeta.setPosition(posicion);
    tarjeta.setFillColor(sf::Color(245, 245, 245));
    tarjeta.setOutlineColor(colorPrincipal());
    tarjeta.setOutlineThickness(6.f);
    destino.draw(tarjeta);

    sf::RectangleShape cabecera({tamano.x, 90.f});
    cabecera.setPosition(posicion);
    cabecera.setFillColor(colorPrincipal());
    destino.draw(cabecera);

    // Titulo con un leve "latido"
    sf::Text tituloTexto = Texto::crear(titulo(), 46);
    tituloTexto.setOutlineColor(Colores::ajustarBrillo(colorPrincipal(), 0.5f));
    tituloTexto.setOutlineThickness(2.f);
    Texto::centrar(tituloTexto, {ventana.x / 2.f, posicion.y + 45.f});
    float escala = 1.f + 0.04f * std::sin(tiempo * 4.f);
    tituloTexto.setScale({escala, escala});
    destino.draw(tituloTexto);

    sf::Text cuerpo = Texto::crear(texto, 20, Colores::textoOscuro);
    Texto::centrar(cuerpo, {ventana.x / 2.f, posicion.y + 145.f});
    destino.draw(cuerpo);

    sf::Text ayuda = Texto::crear("Presiona cualquier tecla para salir", 15, sf::Color(110, 110, 110));
    Texto::centrar(ayuda, {ventana.x / 2.f, posicion.y + tamano.y - 30.f});
    destino.draw(ayuda);
}

// ---------------- Fabrica ----------------

std::unique_ptr<Mensaje> crearMensaje(TipoMensaje tipo, const std::string& texto) {
    switch (tipo) {
        case TipoMensaje::Victoria: return std::make_unique<MensajeVictoria>(texto);
        case TipoMensaje::Derrota:  return std::make_unique<MensajeDerrota>(texto);
        case TipoMensaje::Aviso:
        default:                    return std::make_unique<MensajeAviso>(texto);
    }
}
