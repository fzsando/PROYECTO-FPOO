#pragma once
#include <SFML/Graphics/Rect.hpp>

// Distribucion de la pantalla (en pixeles). Ventana de 600 x 800.
//
//   +--------------------------------+
//   |  [P1]   [P2]   [P3]   [P4]     |  zonas de parqueo
//   |  o o (o) o o     En espera: 7  |  fila rotatoria + fila estatica
//   |  +--------------------------+  |
//   |  |                          |  |
//   |  |         TABLERO          |  |
//   |  |                          |  |
//   |  +--------------------------+  |
//   |  Vehiculo: _                   |  linea de entrada
//   +--------------------------------+
namespace Medidas {
    inline constexpr unsigned anchoVentana = 600;
    inline constexpr unsigned altoVentana = 800;

    inline const sf::FloatRect areaZonas{{25.f, 25.f}, {550.f, 120.f}};
    inline const sf::FloatRect areaFilas{{25.f, 150.f}, {550.f, 75.f}};
    inline const sf::FloatRect areaTablero{{25.f, 240.f}, {550.f, 500.f}};
    inline const sf::FloatRect areaEntrada{{25.f, 748.f}, {550.f, 40.f}};
}
