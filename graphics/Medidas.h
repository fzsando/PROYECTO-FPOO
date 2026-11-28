#pragma once
#include <SFML/Graphics/Rect.hpp>

// Distribucion de la pantalla (en pixeles). Ventana de 600 x 760.
//
//   +--------------------------------------+
//   | Fila rotatoria       | Faltan por    |  fila rotatoria + pasajeros
//   |  o o (o) o o         | subir: o6 o4  |  que faltan de cada color
//   |  [P1]  [P2]  [P3]  [P4]              |  zonas de parqueo
//   |      +--------------------+          |
//   |      |      TABLERO       |          |
//   |      +--------------------+          |
//   |  Vehiculo: _                         |  linea de entrada
//   +--------------------------------------+
namespace Medidas {
    inline constexpr unsigned anchoVentana = 600;
    inline constexpr unsigned altoVentana = 760;

    inline const sf::FloatRect areaFilas{{25.f, 18.f}, {320.f, 92.f}};
    inline const sf::FloatRect areaGrupos{{355.f, 18.f}, {220.f, 92.f}};
    inline const sf::FloatRect areaZonas{{25.f, 120.f}, {550.f, 88.f}};
    inline const sf::FloatRect areaTablero{{25.f, 232.f}, {550.f, 462.f}};
    inline const sf::FloatRect areaEntrada{{25.f, 708.f}, {550.f, 40.f}};

    inline constexpr float anchoMaximoZona = 112.f;
    inline constexpr float separacionZonas = 14.f;
    inline constexpr float celdaMaxima = 62.f;      // tamano maximo de una celda del tablero

    inline constexpr float velocidadVehiculo = 520.f;  // pixeles por segundo en las animaciones
}
