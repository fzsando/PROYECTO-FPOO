#include "board_graphics.h"


void Graphics::run(){
    window.create(sf::VideoMode({600,800}),"Bus Fever Party"); //create the window
    window.setFramerateLimit(30);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) //close the window if the event «closed» arrives
                window.close();
        }
        draw(); //draw the window, whitout this in the while only the first frame is show
    }
}

void Graphics::draw() {
    window.clear();
    window.display();
}
