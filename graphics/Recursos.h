#pragma once
#include <SFML/Graphics.hpp>
#include <string>

// Carga texturas y la fuente UNA sola vez y las reutiliza (cache).
// Las rutas son relativas a la carpeta "graphics/". Si el programa se ejecuta
// desde otra carpeta, se llama a Recursos::setCarpeta(...) al inicio.
class Recursos {
public:
    static void setCarpeta(const std::string& carpeta);
    static const sf::Texture& textura(const std::string& nombreArchivo);  // ej: "car_2.png"
    static const sf::Font& fuente();

private:
    static std::string& carpeta();
};

// Utilidades de texto compartidas por todos los elementos graficos.
namespace Texto {
    // Permite escribir tildes y la letra n con virgulilla desde un std::string UTF-8.
    sf::String utf8(const std::string& texto);

    sf::Text crear(const std::string& texto, unsigned tamano, sf::Color color = sf::Color::White);

    // Centra el texto en un punto (los textos de SFML tienen un margen superior propio).
    void centrar(sf::Text& texto, sf::Vector2f centro);
}
