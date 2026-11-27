#pragma once
#include "DatosGraficos.h"
#include "ElementoGrafico.h"
#include "Mensajes.h"
#include "VehiculoGrafico.h"
#include <memory>
#include <string>
#include <vector>

// Ventana del juego. Es la UNICA clase que el resto del proyecto necesita usar
// (por ejemplo, desde una clase VistaGrafica que implemente IVista).
//
// Guarda la escena como una lista de ElementoGrafico y la dibuja con un solo
// ciclo: no sabe ni le importa que tipo concreto es cada elemento.
class PantallaJuego {
public:
    PantallaJuego();

    bool estaAbierta() const;
    void cerrar();

    // Reconstruye la escena con el estado actual del juego (llamar despues de cada movimiento).
    void actualizar(const EstadoGrafico& estado);

    // Muestra un aviso temporal o una pantalla de victoria/derrota.
    void mostrarMensaje(TipoMensaje tipo, const std::string& texto);

    // Espera a que el jugador elija un vehiculo: clic sobre el, o escribir el numero + Enter.
    // Devuelve el numero elegido (puede no existir: eso lo valida la logica),
    // o -1 si el jugador cerro la ventana.
    int pedirSeleccion();

    // Mantiene la pantalla final hasta que el jugador presione una tecla o cierre la ventana.
    void esperarCierre();

    // Dibuja un solo cuadro (para quien quiera manejar su propio ciclo).
    void dibujarCuadro();

    // Guarda una imagen de lo que se ve en la ventana (util para la documentacion).
    bool capturar(const std::string& rutaImagen);

private:
    void avanzarTiempo();
    void dibujarEscena(sf::RenderTarget& destino) const;
    void dibujarEntrada(sf::RenderTarget& destino) const;
    void resaltarVehiculoEn(sf::Vector2f punto);

    sf::RenderWindow ventana;
    sf::Clock reloj;

    std::vector<std::unique_ptr<ElementoGrafico>> escena;
    std::vector<VehiculoGrafico*> vehiculos;  // apuntan a elementos de "escena" (para detectar clics)
    std::vector<std::unique_ptr<Mensaje>> mensajes;

    bool esperandoSeleccion = false;
    std::string entrada;  // digitos que el jugador va escribiendo
};
