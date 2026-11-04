#pragma once
#include <SFML/Graphics/Texture.hpp>
#include <map>
#include <string>

class Textures {
public:
    static const sf::Texture& get(const std::string& route) {
        static std::map<std::string, sf::Texture> cache;
        auto it = cache.find(route);
        if (it == cache.end())
            it = cache.emplace(route, sf::Texture(route)).first;
        return it->second;
    }
};
