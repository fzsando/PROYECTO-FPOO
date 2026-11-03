#pragma once //Replace the indef and define with this
#include <SFML/Graphics.hpp> //Library for the drawing
#include <SFML/Graphics/View.hpp> //camera config


class Graphics {
public:
    virtual ~Graphics() = default;
    void run();
protected:
    virtual void draw();
    sf::RenderWindow window;
};


