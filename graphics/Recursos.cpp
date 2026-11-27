#include "Recursos.h"
#include <map>

std::string& Recursos::carpeta() {
    static std::string ruta = "graphics/";
    return ruta;
}

void Recursos::setCarpeta(const std::string& nuevaCarpeta) {
    carpeta() = nuevaCarpeta;
    if (!carpeta().empty() && carpeta().back() != '/')
        carpeta() += '/';
}

const sf::Texture& Recursos::textura(const std::string& nombreArchivo) {
    static std::map<std::string, sf::Texture> cache;
    auto it = cache.find(nombreArchivo);
    if (it == cache.end()) {
        sf::Texture nueva(carpeta() + "textures/" + nombreArchivo);  // lanza sf::Exception si no existe
        nueva.setSmooth(true);
        it = cache.emplace(nombreArchivo, std::move(nueva)).first;
    }
    return it->second;
}

const sf::Font& Recursos::fuente() {
    static const sf::Font fuente(carpeta() + "fuentes/DejaVuSans-Bold.ttf");
    return fuente;
}

namespace Texto {

sf::String utf8(const std::string& texto) {
    return sf::String::fromUtf8(texto.begin(), texto.end());
}

sf::Text crear(const std::string& texto, unsigned tamano, sf::Color color) {
    sf::Text t(Recursos::fuente(), utf8(texto), tamano);
    t.setFillColor(color);
    return t;
}

void centrar(sf::Text& texto, sf::Vector2f centro) {
    sf::FloatRect limites = texto.getLocalBounds();
    texto.setOrigin({limites.position.x + limites.size.x / 2.f,
                     limites.position.y + limites.size.y / 2.f});
    texto.setPosition(centro);
}

}
