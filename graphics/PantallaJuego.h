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

    // Muestra el estado actual del juego (llamar despues de cada movimiento).
    // Compara con el estado anterior y ANIMA los cambios:
    //  - un vehiculo que cambio de celda se desliza en linea recta hasta ella;
    //  - un vehiculo que ya no esta en el tablero avanza recto hasta salir por el borde;
    //  - un vehiculo que ya no esta en su zona de parqueo se va (se llenó).
    // La vista no decide nada: solo muestra la diferencia entre los dos estados.
    void actualizar(const EstadoGrafico& estado);

    // Muestra un aviso temporal o una pantalla de victoria/derrota.
    void mostrarMensaje(TipoMensaje tipo, const std::string& texto);

    // Espera a que el jugador elija un vehiculo: clic sobre el, o escribir el numero + Enter.
    // Devuelve el numero elegido (puede no existir: eso lo valida la logica),
    // o -1 si el jugador cerro la ventana o presiono Escape (abandona la partida).
    int pedirSeleccion();

    // Mantiene la pantalla final hasta que el jugador presione una tecla o cierre la ventana.
    // Con una tecla la ventana sigue abierta (estaAbierta() == true); si la cerro, queda cerrada.
    void esperarCierre();

    // Deja la pantalla quieta unos segundos (por ejemplo, para que se vea el abordaje).
    void pausa(float segundos);

    // Dibuja un solo cuadro (para quien quiera manejar su propio ciclo).
    void dibujarCuadro();

    // Activa o desactiva las animaciones (desactivadas, los cambios se ven al instante).
    void setAnimaciones(bool activadas);

    // Guarda una imagen de lo que se ve en la ventana (util para la documentacion).
    bool capturar(const std::string& rutaImagen);

private:
    void construirEscena(const EstadoGrafico& estado);
    void animarVehiculosDelTablero(const EstadoGrafico& nuevo);
    void animarVehiculosQueSalenDeZonas(const EstadoGrafico& nuevo);
    void reproducirAnimaciones();

    void avanzarTiempo();
    void dibujarEscena(sf::RenderTarget& destino) const;
    void dibujarEntrada(sf::RenderTarget& destino) const;
    void resaltarVehiculoEn(sf::Vector2f punto);

    static sf::FloatRect rectanguloZona(int indice, int cantidadZonas);

    sf::RenderWindow ventana;
    sf::Clock reloj;

    std::vector<std::unique_ptr<ElementoGrafico>> escena;
    std::vector<std::unique_ptr<ElementoGrafico>> animaciones;
    std::vector<VehiculoGrafico*> vehiculos;  // apuntan a elementos de "escena" (para detectar clics)
    std::vector<std::unique_ptr<Mensaje>> mensajes;

    EstadoGrafico estadoAnterior;
    bool hayEstadoAnterior = false;
    bool animacionesActivadas = true;

    bool esperandoSeleccion = false;
    std::string entrada;  // digitos que el jugador va escribiendo
};
