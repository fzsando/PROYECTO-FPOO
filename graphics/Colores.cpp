#include "Colores.h"
#include <algorithm>
#include <cctype>
#include <map>

namespace Colores {

std::string normalizar(const std::string& texto) {
    std::string resultado;
    for (char c : texto) {
        if (!std::isspace(static_cast<unsigned char>(c)))
            resultado += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return resultado;
}

sf::Color desdeNombre(const std::string& nombre) {
    static const std::map<std::string, sf::Color> paleta = {
        {"ROJO",     sf::Color(220, 50, 47)},
        {"AZUL",     sf::Color(38, 110, 220)},
        {"VERDE",    sf::Color(60, 170, 70)},
        {"AMARILLO", sf::Color(240, 200, 30)},
        {"NARANJA",  sf::Color(245, 130, 30)},
        {"MORADO",   sf::Color(140, 70, 190)},
        {"ROSADO",   sf::Color(240, 110, 170)},
        {"ROSA",     sf::Color(240, 110, 170)},
        {"CIAN",     sf::Color(40, 190, 200)},
        {"BLANCO",   sf::Color(240, 240, 240)},
        {"NEGRO",    sf::Color(45, 45, 45)},
    };
    auto it = paleta.find(normalizar(nombre));
    return it != paleta.end() ? it->second : sf::Color(170, 170, 170);
}

sf::Color ajustarBrillo(sf::Color color, float factor) {
    auto canal = [factor](std::uint8_t c) {
        float valor = factor <= 1.f ? c * factor : c + (255 - c) * (factor - 1.f);
        return static_cast<std::uint8_t>(std::clamp(valor, 0.f, 255.f));
    };
    return sf::Color(canal(color.r), canal(color.g), canal(color.b), color.a);
}

}
