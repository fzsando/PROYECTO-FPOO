#include "GruposPasajerosGrafica.h"
#include "Colores.h"
#include "PasajeroGrafico.h"
#include "Recursos.h"

GruposPasajerosGrafica::GruposPasajerosGrafica(const std::vector<DatosGrupo>& grupos, sf::FloatRect area)
    : grupos(grupos), area(area) {}

void GruposPasajerosGrafica::dibujar(sf::RenderTarget& destino) const {
    int total = 0;
    for (const DatosGrupo& g : grupos)
        total += g.faltan;

    sf::Text titulo = Texto::crear("Faltan por subir: " + std::to_string(total), 14, Colores::textoOscuro);
    titulo.setPosition({area.position.x, area.position.y - 4.f});
    destino.draw(titulo);

    // Hasta 3 grupos por fila
    const int porFila = 3;
    const float anchoCelda = area.size.x / porFila;
    const float altoCelda = 34.f;
    for (int i = 0; i < static_cast<int>(grupos.size()); i++) {
        const DatosGrupo& g = grupos[i];
        sf::Vector2f esquina{area.position.x + (i % porFila) * anchoCelda,
                             area.position.y + 22.f + (i / porFila) * altoCelda};
        bool completo = g.faltan <= 0;

        sf::RectangleShape fondo({anchoCelda - 6.f, altoCelda - 4.f});
        fondo.setPosition(esquina);
        fondo.setFillColor(completo ? sf::Color(120, 160, 120, 120) : sf::Color(125, 125, 130));
        fondo.setOutlineColor(sf::Color(100, 100, 105));
        fondo.setOutlineThickness(1.f);
        destino.draw(fondo);

        PasajeroGrafico icono(g.color, {esquina.x + 15.f, esquina.y + 15.f}, 22.f);
        icono.dibujar(destino);

        sf::Text cantidad = Texto::crear(completo ? "listo" : "x " + std::to_string(g.faltan),
                                         completo ? 12 : 16, completo ? sf::Color(30, 90, 30) : Colores::texto);
        cantidad.setPosition({esquina.x + 30.f, esquina.y + (completo ? 8.f : 5.f)});
        destino.draw(cantidad);
    }
}
