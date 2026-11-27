#include "FilasPasajerosGrafica.h"
#include "Colores.h"
#include "Recursos.h"
#include <algorithm>

namespace {
    const float anchoFilaRotatoria = 410.f;  // el resto queda para la fila estatica
}

FilasPasajerosGrafica::FilasPasajerosGrafica(const DatosFilas& datos, sf::FloatRect area)
    : datos(datos), area(area) {
    int puestos = std::max<int>(1, static_cast<int>(datos.rotatoria.size()));
    separacion = std::min(42.f, (anchoFilaRotatoria - 20.f) / puestos);
    radioPuesto = std::min(16.f, separacion * 0.42f);

    for (int i = 0; i < static_cast<int>(datos.rotatoria.size()); i++) {
        if (!datos.rotatoria[i].empty())
            pasajeros.emplace_back(datos.rotatoria[i], centroPuesto(i), radioPuesto * 1.5f);
    }
}

sf::Vector2f FilasPasajerosGrafica::centroPuesto(int indice) const {
    return {area.position.x + 10.f + separacion * (indice + 0.5f), area.position.y + 53.f};
}

void FilasPasajerosGrafica::dibujar(sf::RenderTarget& destino) const {
    sf::Text titulo = Texto::crear("Fila rotatoria", 14, Colores::textoOscuro);
    titulo.setPosition({area.position.x + 4.f, area.position.y - 4.f});
    destino.draw(titulo);

    int puestos = static_cast<int>(datos.rotatoria.size());

    // "Cinta" sobre la que giran los pasajeros
    if (puestos > 0) {
        sf::RectangleShape cinta({separacion * puestos, radioPuesto * 2.f + 12.f});
        cinta.setPosition({area.position.x + 10.f, centroPuesto(0).y - radioPuesto - 6.f});
        cinta.setFillColor(sf::Color(95, 95, 100));
        cinta.setOutlineColor(sf::Color(70, 70, 75));
        cinta.setOutlineThickness(2.f);
        destino.draw(cinta);
    }

    // Puestos (vacios o con pasajero)
    for (int i = 0; i < puestos; i++) {
        sf::CircleShape puesto(radioPuesto);
        puesto.setOrigin({radioPuesto, radioPuesto});
        puesto.setPosition(centroPuesto(i));
        puesto.setFillColor(sf::Color(125, 125, 130));
        bool embarque = (i == datos.posicionEmbarque);
        puesto.setOutlineColor(embarque ? Colores::resaltado : sf::Color(160, 160, 165));
        puesto.setOutlineThickness(embarque ? 3.f : 1.f);
        destino.draw(puesto);
    }
    for (const PasajeroGrafico& p : pasajeros)
        p.dibujar(destino);

    // Marcador del puesto de embarque
    if (datos.posicionEmbarque >= 0 && datos.posicionEmbarque < puestos) {
        sf::Vector2f c = centroPuesto(datos.posicionEmbarque);
        float y = c.y - radioPuesto - 8.f;
        sf::ConvexShape marcador(3);
        marcador.setPoint(0, {c.x - 7.f, y - 9.f});
        marcador.setPoint(1, {c.x + 7.f, y - 9.f});
        marcador.setPoint(2, {c.x, y});
        marcador.setFillColor(Colores::resaltado);
        marcador.setOutlineColor(Colores::textoOscuro);
        marcador.setOutlineThickness(1.f);
        destino.draw(marcador);
    }

    // Fila estatica: icono + cantidad que espera
    float xEstatica = area.position.x + anchoFilaRotatoria + 15.f;
    sf::Text tituloEstatica = Texto::crear("En espera", 14, Colores::textoOscuro);
    tituloEstatica.setPosition({xEstatica, area.position.y - 4.f});
    destino.draw(tituloEstatica);

    PasajeroGrafico icono("BLANCO", {xEstatica + 18.f, area.position.y + 53.f}, 26.f);
    icono.dibujar(destino);

    sf::Text cantidad = Texto::crear("x " + std::to_string(datos.cantidadEstatica), 22, Colores::textoOscuro);
    cantidad.setPosition({xEstatica + 40.f, area.position.y + 38.f});
    destino.draw(cantidad);
}
