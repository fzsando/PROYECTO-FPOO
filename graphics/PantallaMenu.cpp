#include "PantallaMenu.h"
#include "Colores.h"
#include "Medidas.h"
#include "Recursos.h"

PantallaMenu::PantallaMenu(int cantidadNiveles) : cantidadNiveles(cantidadNiveles) {}

void PantallaMenu::armarBotones(Vista vista) {
    opciones.clear();
    const float ancho = 320.f, alto = 62.f, separacion = 20.f;
    const float x = (Medidas::anchoVentana - ancho) / 2.f;
    float y = 300.f;

    auto agregar = [&](const std::string& texto, Accion accion, sf::Color color, int nivel = 0) {
        opciones.push_back({Boton(texto, {{x, y}, {ancho, alto}}, color), accion, nivel});
        y += alto + separacion;
    };

    if (vista == Vista::Principal) {
        agregar("Iniciar", Accion::Iniciar, sf::Color(46, 160, 67));
        agregar("Seleccionar nivel", Accion::ElegirNivel, sf::Color(40, 110, 200));
        agregar("Salir", Accion::Salir, sf::Color(200, 45, 45));
    } else {
        for (int n = 1; n <= cantidadNiveles; n++)
            agregar("Nivel " + std::to_string(n), Accion::Jugar, sf::Color(40, 110, 200), n);
        agregar("Volver", Accion::Volver, sf::Color(110, 110, 110));
    }
}

ResultadoMenu PantallaMenu::mostrar() {
    sf::RenderWindow ventana(sf::VideoMode({Medidas::anchoVentana, Medidas::altoVentana}),
                             "Bus Fever Party");
    ventana.setFramerateLimit(60);

    Vista vista = Vista::Principal;
    armarBotones(vista);

    while (ventana.isOpen()) {
        // Resalta el boton que esta debajo del mouse
        sf::Vector2f raton = ventana.mapPixelToCoords(sf::Mouse::getPosition(ventana));
        for (Opcion& o : opciones)
            o.boton.setResaltado(o.boton.contiene(raton));

        bool hayAccion = false;
        Accion accion = Accion::Salir;
        int nivel = 1;

        while (const std::optional evento = ventana.pollEvent()) {
            if (evento->is<sf::Event::Closed>()) {
                hayAccion = true;
                accion = Accion::Salir;
            } else if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {
                if (tecla->code == sf::Keyboard::Key::Escape) {
                    hayAccion = true;
                    accion = (vista == Vista::Niveles) ? Accion::Volver : Accion::Salir;
                }
            } else if (const auto* clic = evento->getIf<sf::Event::MouseButtonPressed>()) {
                if (clic->button != sf::Mouse::Button::Left)
                    continue;
                sf::Vector2f punto = ventana.mapPixelToCoords(clic->position);
                for (const Opcion& o : opciones) {
                    if (o.boton.contiene(punto)) {
                        hayAccion = true;
                        accion = o.accion;
                        nivel = o.nivel;
                        break;
                    }
                }
            }
        }

        if (hayAccion) {
            switch (accion) {
                case Accion::Iniciar:     ventana.close(); return {true, 1};
                case Accion::Jugar:       ventana.close(); return {true, nivel};
                case Accion::Salir:       ventana.close(); return {};
                case Accion::ElegirNivel: vista = Vista::Niveles;   armarBotones(vista); break;
                case Accion::Volver:      vista = Vista::Principal; armarBotones(vista); break;
            }
        }

        // Dibujo
        ventana.clear(Colores::fondoVentana);

        sf::Text titulo = Texto::crear("BUS FEVER PARTY", 44);
        titulo.setOutlineColor(Colores::textoOscuro);
        titulo.setOutlineThickness(3.f);
        Texto::centrar(titulo, {Medidas::anchoVentana / 2.f, 150.f});
        ventana.draw(titulo);

        sf::Text subtitulo = Texto::crear(
            vista == Vista::Principal ? "Estaciona los vehículos y sube a los pasajeros"
                                      : "Elige un nivel",
            20, Colores::textoOscuro);
        Texto::centrar(subtitulo, {Medidas::anchoVentana / 2.f, 215.f});
        ventana.draw(subtitulo);

        for (const Opcion& o : opciones)
            o.boton.dibujar(ventana);

        ventana.display();
    }
    return {};
}
