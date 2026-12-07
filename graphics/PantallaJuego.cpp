#include "PantallaJuego.h"
#include "Colores.h"
#include "FilasPasajerosGrafica.h"
#include "Fondo.h"
#include "GruposPasajerosGrafica.h"
#include "Medidas.h"
#include "Recursos.h"
#include "TableroGrafico.h"
#include "VehiculoEnMovimiento.h"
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

namespace {
    // Rectangulo que ocupa un vehiculo en el tablero segun su direccion y largo.
    sf::FloatRect rectanguloVehiculo(const TableroGrafico& cuadricula, const DatosVehiculo& v) {
        return esHorizontal(v.direccion) ? cuadricula.rectanguloCeldas(v.x, v.y, v.largo, 1)
                                         : cuadricula.rectanguloCeldas(v.x, v.y, 1, v.largo);
    }

    const DatosVehiculo* buscarVehiculo(const std::vector<DatosVehiculo>& lista, int id) {
        for (const DatosVehiculo& v : lista)
            if (v.id == id)
                return &v;
        return nullptr;
    }

    // Recorrido en linea recta, en la direccion del vehiculo, hasta salir completo del tablero.
    sf::Vector2f recorridoHastaSalir(sf::FloatRect vehiculo, sf::FloatRect tablero, Direccion direccion) {
        const float extra = 8.f;  // para que tambien salga la sombra
        switch (direccion) {
            case Direccion::Arriba:
                return {0.f, -(vehiculo.position.y + vehiculo.size.y - tablero.position.y) - extra};
            case Direccion::Abajo:
                return {0.f, tablero.position.y + tablero.size.y - vehiculo.position.y + extra};
            case Direccion::Izquierda:
                return {-(vehiculo.position.x + vehiculo.size.x - tablero.position.x) - extra, 0.f};
            case Direccion::Derecha:
            default:
                return {tablero.position.x + tablero.size.x - vehiculo.position.x + extra, 0.f};
        }
    }
}

sf::FloatRect PantallaJuego::rectanguloZona(int indice, int cantidadZonas) {
    const float separacion = Medidas::separacionZonas;
    float ancho = std::min(Medidas::anchoMaximoZona,
                           (Medidas::areaZonas.size.x - separacion * (cantidadZonas - 1)) / cantidadZonas);
    float anchoTotal = ancho * cantidadZonas + separacion * (cantidadZonas - 1);
    float x0 = Medidas::areaZonas.position.x + (Medidas::areaZonas.size.x - anchoTotal) / 2.f;
    return sf::FloatRect({x0 + indice * (ancho + separacion), Medidas::areaZonas.position.y},
                         {ancho, Medidas::areaZonas.size.y});
}

void PantallaJuego::setAnimaciones(bool activadas) {
    animacionesActivadas = activadas;
}

void PantallaJuego::actualizar(const EstadoGrafico& estado) {
    bool mismoTablero = hayEstadoAnterior && estadoAnterior.filas == estado.filas &&
                        estadoAnterior.columnas == estado.columnas;
    if (animacionesActivadas && mismoTablero && ventana.isOpen()) {
        animarVehiculosDelTablero(estado);       // 1) el vehiculo elegido avanza recto
        animarVehiculosQueSalenDeZonas(estado);  // 2) los vehiculos llenos se van
    }
    construirEscena(estado);
    estadoAnterior = estado;
    hayEstadoAnterior = true;
}

void PantallaJuego::animarVehiculosDelTablero(const EstadoGrafico& nuevo) {
    TableroGrafico cuadricula(nuevo.filas, nuevo.columnas, Medidas::areaTablero);

    // Mientras se mueve, el resto de la pantalla sigue como estaba antes
    EstadoGrafico intermedio = estadoAnterior;
    intermedio.vehiculos.clear();

    for (const DatosVehiculo& antes : estadoAnterior.vehiculos) {
        const DatosVehiculo* despues = buscarVehiculo(nuevo.vehiculos, antes.id);
        if (despues && despues->x == antes.x && despues->y == antes.y) {
            intermedio.vehiculos.push_back(antes);  // no se movio
            continue;
        }
        sf::FloatRect desde = rectanguloVehiculo(cuadricula, antes);
        sf::Vector2f recorrido = despues ? rectanguloVehiculo(cuadricula, *despues).position - desde.position
                                         : recorridoHastaSalir(desde, cuadricula.getArea(), antes.direccion);
        animaciones.push_back(std::make_unique<VehiculoEnMovimiento>(
            crearVehiculoGrafico(antes, desde), recorrido, cuadricula.getArea(), Medidas::velocidadVehiculo));
    }

    if (!animaciones.empty()) {
        construirEscena(intermedio);
        reproducirAnimaciones();
    }
}

void PantallaJuego::animarVehiculosQueSalenDeZonas(const EstadoGrafico& nuevo) {
    int cantidadZonas = std::max<int>(4, static_cast<int>(estadoAnterior.zonas.size()));
    for (int i = 0; i < static_cast<int>(estadoAnterior.zonas.size()); i++) {
        const DatosZona& antes = estadoAnterior.zonas[i];
        if (!antes.ocupada)
            continue;
        bool sigueAhi = i < static_cast<int>(nuevo.zonas.size()) && nuevo.zonas[i].ocupada &&
                        nuevo.zonas[i].vehiculo.id == antes.vehiculo.id;
        if (sigueAhi)
            continue;

        // Sale hacia arriba, recortado dentro de su zona
        sf::FloatRect zona = rectanguloZona(i, cantidadZonas);
        DatosVehiculo saliendo = antes.vehiculo;
        saliendo.direccion = Direccion::Arriba;
        sf::FloatRect desde = ZonaParqueoGrafica::areaVehiculo(saliendo, zona);
        auto vehiculo = crearVehiculoGrafico(saliendo, desde);
        vehiculo->setMostrarCapacidad(false);
        sf::Vector2f recorrido{0.f, -(desde.position.y + desde.size.y - zona.position.y) - 8.f};
        animaciones.push_back(std::make_unique<VehiculoEnMovimiento>(
            std::move(vehiculo), recorrido, zona, Medidas::velocidadVehiculo * 0.5f));
    }

    if (!animaciones.empty()) {
        construirEscena(nuevo);  // la zona ya aparece libre debajo del vehiculo que se va
        reproducirAnimaciones();
    }
}

void PantallaJuego::reproducirAnimaciones() {
    esperandoSeleccion = false;
    reloj.restart();
    auto hayActivas = [this]() {
        return std::any_of(animaciones.begin(), animaciones.end(),
                           [](const std::unique_ptr<ElementoGrafico>& a) { return a->estaActivo(); });
    };
    while (ventana.isOpen() && hayActivas()) {
        while (const std::optional evento = ventana.pollEvent()) {
            if (evento->is<sf::Event::Closed>())
                ventana.close();
        }
        dibujarCuadro();
    }
    animaciones.clear();
}

void PantallaJuego::construirEscena(const EstadoGrafico& estado) {
    escena.clear();
    vehiculos.clear();

    escena.push_back(std::make_unique<Fondo>());

    // Arriba: fila rotatoria y pasajeros que faltan por color
    escena.push_back(std::make_unique<FilasPasajerosGrafica>(estado.filasPasajeros, Medidas::areaFilas));
    escena.push_back(std::make_unique<GruposPasajerosGrafica>(estado.grupos, Medidas::areaGrupos));

    // Zonas de parqueo (siempre se dibujan al menos 4)
    int cantidadZonas = std::max<int>(4, static_cast<int>(estado.zonas.size()));
    for (int i = 0; i < cantidadZonas; i++) {
        DatosZona zona;
        if (i < static_cast<int>(estado.zonas.size()))
            zona = estado.zonas[i];
        else
            zona.numero = i + 1;
        escena.push_back(std::make_unique<ZonaParqueoGrafica>(zona, rectanguloZona(i, cantidadZonas)));
    }

    // Tablero
    auto tablero = std::make_unique<TableroGrafico>(estado.filas, estado.columnas, Medidas::areaTablero);
    const TableroGrafico& cuadricula = *tablero;
    escena.push_back(std::move(tablero));

    // Vehiculos del tablero: la fabrica decide si es CarroGrafico o BusGrafico
    for (const DatosVehiculo& datos : estado.vehiculos) {
        std::unique_ptr<VehiculoGrafico> vehiculo = crearVehiculoGrafico(datos, rectanguloVehiculo(cuadricula, datos));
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
                else if (tecla->code == sf::Keyboard::Key::Escape) {
                    if (entrada.empty()) {  // sin numero a medias: el jugador abandona la partida
                        esperandoSeleccion = false;
                        return -1;
                    }
                    entrada.clear();
                }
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

void PantallaJuego::pausa(float segundos) {
    if (!animacionesActivadas)
        return;
    esperandoSeleccion = false;
    sf::Clock espera;
    while (ventana.isOpen() && espera.getElapsedTime().asSeconds() < segundos) {
        while (const std::optional evento = ventana.pollEvent()) {
            if (evento->is<sf::Event::Closed>())
                ventana.close();
        }
        dibujarCuadro();
    }
}

void PantallaJuego::esperarCierre() {
    sf::Clock espera;  // evita que la misma tecla Enter de la seleccion cierre la pantalla al instante
    while (ventana.isOpen()) {
        while (const std::optional evento = ventana.pollEvent()) {
            bool listo = espera.getElapsedTime().asSeconds() > 0.5f;
            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
                return;
            }
            // Con una tecla o un clic la ventana sigue abierta: quien llamo decide que sigue
            // (por ejemplo, volver al menu principal).
            if (listo && (evento->is<sf::Event::KeyPressed>() || evento->is<sf::Event::MouseButtonPressed>()))
                return;
        }
        dibujarCuadro();
    }
}

void PantallaJuego::avanzarTiempo() {
    float segundos = reloj.restart().asSeconds();
    for (auto& elemento : escena)
        elemento->actualizar(segundos);
    for (auto& animacion : animaciones)
        animacion->actualizar(segundos);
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
    for (const auto& animacion : animaciones)
        animacion->dibujar(destino);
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
