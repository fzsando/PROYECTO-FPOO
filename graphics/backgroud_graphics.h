#pragma once
#include "board_graphics.h"
#include <SFML/Graphics/RectangleShape.hpp>

class Background : public Graphics {
public:
    Background();
protected:
    void draw() override;
private:
    sf::RectangleShape short_car;
    sf::RectangleShape outline;
    sf::RectangleShape floor_1;
    sf::RectangleShape floor_2;
};
