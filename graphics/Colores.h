#pragma once
#include <SFML/Graphics/Color.hpp>
#include <string>

// Paleta del juego en un solo lugar: si quieren cambiar un color, se cambia aqui.
namespace Colores {
    // Convierte "rojo", "Rojo" o "ROJO" en "ROJO".
    std::string normalizar(const std::string& texto);

    // Color de un vehiculo o pasajero segun su nombre. Desconocido = gris.
    sf::Color desdeNombre(const std::string& nombre);

    // Mezcla un color con negro (factor < 1) o con blanco (factor > 1).
    sf::Color ajustarBrillo(sf::Color color, float factor);

    inline const sf::Color fondoVentana{120, 130, 140};
    inline const sf::Color pisoTablero{130, 130, 130};
    inline const sf::Color pisoSuperior{155, 155, 155};
    inline const sf::Color borde{110, 110, 110};
    inline const sf::Color celdaClara{142, 142, 142};
    inline const sf::Color celdaOscura{134, 134, 134};
    inline const sf::Color lineaCalle{230, 230, 230};
    inline const sf::Color resaltado{255, 215, 0};
    inline const sf::Color texto{255, 255, 255};
    inline const sf::Color textoOscuro{40, 40, 40};
}
