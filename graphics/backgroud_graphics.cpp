#include "backgroud_graphics.h"
#include "textures_loader_graphics.h"
namespace  {

    sf::Texture load(const std::string& route) {
        return sf::Texture();
    }
}
Background::Background() {

    outline.setFillColor(sf::Color(120,130,140));
    outline.setSize({600.f,800.f});
    outline.setPosition({0.f,0.f});

    floor_1.setFillColor(sf::Color(130, 130, 130));
    floor_1.setOutlineColor(sf::Color(120,120,120));
    floor_1.setOutlineThickness(5);
    floor_1.setSize({550.f, 700.f});
    floor_1.setPosition({25.f, 75.f});

    floor_2.setFillColor(sf::Color(155, 155, 155));
    floor_2.setOutlineColor(sf::Color(120,120,120));
    floor_2.setOutlineThickness(5);
    floor_2.setSize({550.f, 200.f});
    floor_2.setPosition({25.f, 25.f});

    short_car.setTexture(&Textures::get("textures/short_car.png"));
    short_car.setPosition({100.f,100.f});
    short_car.setSize({100,100});
    short_car.setFillColor(sf::Color::Cyan);
}

void Background::draw() {
    window.clear();
    window.draw(outline);
    window.draw(floor_1);
    window.draw(floor_2);
    window.draw(short_car);
    window.display();
}
