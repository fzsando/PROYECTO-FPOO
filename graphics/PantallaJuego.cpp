#include "PantallaJuego.h"
#include "Colores.h"
#include "FilasPasajerosGrafica.h"
#include "Fondo.h"
#include "Medidas.h"
#include "Recursos.h"
#include "TableroGrafico.h"
#include "ZonaParqueoGrafica.h"
#include <algorithm>

PantallaJuego::PantallaJuego() {
    ventana.create(sf::VideoMode({Medidas::anchoVentana, Medidas::altoVentana}), "Bus Fever Party",
                   sf::Style::Titlebar | sf::Style::Close);
    ventana.setFramerateLimit(60);
    escena.push_back(std::make_unique<Fondo>());
}

bool PantallaJuego::estaAbierta() const {
    return ventana.isOpen();
}

void PantallaJuego::cerrar() {
    ventana.close();
}

void PantallaJuego::actualizar(const EstadoGrafico& estado) {
    escena.clear();
    vehiculos.clear();

    escena.push_back(std::make_unique<Fondo>());

    // Tablero
    auto tablero = std::make_unique<TableroGrafico>(estado.filas, estado.columnas, Medidas::areaTablero);
    const TableroGrafico& cuadricula = *tablero;
    escena.push_back(std::move(tablero));

    // Zonas de parqueo (siempre se dibujan al menos 4)
    int cantidadZonas = std::max<int>(4, static_cast<int>(estado.zonas.size()));
    const float separacion = 12.f;
    float anchoZona = (Medidas::areaZonas.size.x - separacion * (cantidadZonas - 1)) / cantidadZonas;
    for (int i = 0; i < cantidadZonas; i++) {
        DatosZona zona;
        if (i < static_cast<int>(estado.zonas.size()))
            zona = estado.zonas[i];
        else
            zona.numero = i + 1;
        sf::FloatRect area({Medidas::areaZonas.position.x + i * (anchoZona + separacion), Medidas::areaZonas.position.y},
                           {anchoZona, Medidas::areaZonas.size.y});
        escena.push_back(std::make_unique<ZonaParqueoGrafica>(zona, area));
    }

    // Filas de pasajeros
    escena.push_back(std::make_unique<FilasPasajerosGrafica>(estado.filasPasajeros, Medidas::areaFilas));

    // Vehiculos del tablero: la fabrica decide si es CarroGrafico o BusGrafico
    for (const DatosVehiculo& datos : estado.vehiculos) {
        sf::FloatRect area = esHorizontal(datos.direccion)
                                 ? cuadricula.rectanguloCeldas(datos.x, datos.y, datos.largo, 1)
                                 : cuadricula.rectanguloCeldas(datos.x, datos.y, 1, datos.largo);
        std::unique_ptr<VehiculoGrafico> vehiculo = crearVehiculoGrafico(datos, area);
        vehiculos.push_back(vehiculo.get());
        escena.push_back(std::move(vehiculo));
    }
}

void PantallaJuego::mostrarMensaje(TipoMensaje tipo, const std::string& texto) {
    // Un aviso nuevo reemplaza al anterior para que no se amontonen.
    mensajes.erase(std::remove_if(mensajes.begin(), mensajes.end(),
                                  [](const std::unique_ptr<Mensaje>& m) { return !m->terminaPartida(); }),
                   mensajes.end());
    mensajes.push_back(crearMensaje(tipo, texto));
    dibujarCuadro();
}

int PantallaJuego::pedirSeleccion() {
    esperandoSeleccion = true;
    entrada.clear();

    while (ventana.isOpen()) {
        while (const std::optional evento = ventana.pollEvent()) {
            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
                return -1;
            }
            if (const auto* movimiento = evento->getIf<sf::Event::MouseMoved>()) {
                resaltarVehiculoEn(ventana.mapPixelToCoords(movimiento->position));
            }
            if (const auto* clic = evento->getIf<sf::Event::MouseButtonPressed>()) {
                if (clic->button == sf::Mouse::Button::Left) {
                    sf::Vector2f punto = ventana.mapPixelToCoords(clic->position);
                    for (VehiculoGrafico* vehiculo : vehiculos) {
                        if (vehiculo->contiene(punto)) {
                            esperandoSeleccion = false;
                            return vehiculo->getId();
                        }
                    }
                }
            }
            if (const auto* letra = evento->getIf<sf::Event::TextEntered>()) {
                if (letra->unicode >= U'0' && letra->unicode <= U'9' && entrada.size() < 4)
                    entrada += static_cast<char>(letra->unicode);
            }
            if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {
                if (tecla->code == sf::Keyboard::Key::Backspace && !entrada.empty())
                    entrada.pop_back();
                else if (tecla->code == sf::Keyboard::Key::Escape)
                    entrada.clear();
                else if (tecla->code == sf::Keyboard::Key::Enter && !entrada.empty()) {
                    esperandoSeleccion = false;
                    return std::stoi(entrada);
                }
            }
        }
        dibujarCuadro();
    }
    return -1;
}

void PantallaJuego::esperarCierre() {
    sf::Clock espera;  // evita que la misma tecla Enter de la seleccion cierre la pantalla al instante
    while (ventana.isOpen()) {
        while (const std::optional evento = ventana.pollEvent()) {
            bool listo = espera.getElapsedTime().asSeconds() > 0.5f;
            if (evento->is<sf::Event::Closed>() ||
                (listo && (evento->is<sf::Event::KeyPressed>() || evento->is<sf::Event::MouseButtonPressed>()))) {
                ventana.close();
                return;
            }
        }
        dibujarCuadro();
    }
}

void PantallaJuego::avanzarTiempo() {
    float segundos = reloj.restart().asSeconds();
    for (auto& elemento : escena)
        elemento->actualizar(segundos);
    for (auto& mensaje : mensajes)
        mensaje->actualizar(segundos);
    mensajes.erase(std::remove_if(mensajes.begin(), mensajes.end(),
                                  [](const std::unique_ptr<Mensaje>& m) { return !m->estaActivo(); }),
                   mensajes.end());
}

void PantallaJuego::dibujarCuadro() {
    if (!ventana.isOpen())
        return;
    avanzarTiempo();

    dibujarEscena(ventana);
    ventana.display();
}

void PantallaJuego::dibujarEscena(sf::RenderTarget& destino) const {
    destino.clear(Colores::fondoVentana);
    for (const auto& elemento : escena)   // POLIMORFISMO: cada elemento se dibuja a su manera
        elemento->dibujar(destino);
    dibujarEntrada(destino);
    for (const auto& mensaje : mensajes)
        mensaje->dibujar(destino);
}

void PantallaJuego::dibujarEntrada(sf::RenderTarget& destino) const {
    if (!esperandoSeleccion)
        return;
    const sf::FloatRect& area = Medidas::areaEntrada;

    sf::Text etiqueta = Texto::crear("Vehículo:", 18);
    etiqueta.setPosition({area.position.x + 4.f, area.position.y + 8.f});
    destino.draw(etiqueta);

    sf::RectangleShape caja({90.f, 30.f});
    caja.setPosition({area.position.x + 105.f, area.position.y + 4.f});
    caja.setFillColor(sf::Color(245, 245, 245));
    caja.setOutlineColor(Colores::resaltado);
    caja.setOutlineThickness(2.f);
    destino.draw(caja);

    sf::Text digitos = Texto::crear(entrada + "_", 18, Colores::textoOscuro);
    digitos.setPosition({area.position.x + 112.f, area.position.y + 8.f});
    destino.draw(digitos);

    sf::Text ayuda = Texto::crear("clic en un vehículo, o número + Enter", 14, sf::Color(235, 235, 235));
    ayuda.setPosition({area.position.x + 210.f, area.position.y + 11.f});
    destino.draw(ayuda);
}

void PantallaJuego::resaltarVehiculoEn(sf::Vector2f punto) {
    for (VehiculoGrafico* vehiculo : vehiculos)
        vehiculo->setResaltado(vehiculo->contiene(punto));
}

bool PantallaJuego::capturar(const std::string& rutaImagen) {
    sf::RenderTexture lienzo({Medidas::anchoVentana, Medidas::altoVentana});
    dibujarEscena(lienzo);
    lienzo.display();
    return lienzo.getTexture().copyToImage().saveToFile(rutaImagen);
}
