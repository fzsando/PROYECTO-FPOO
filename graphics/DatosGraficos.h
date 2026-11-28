#pragma once
#include <string>
#include <vector>

// Datos que la parte grafica necesita para dibujar el juego.
//
// MODULARIDAD: el modulo graphics NO incluye las clases del modelo
// (Tablero, Vehiculo, FilaRotatoria...). El Controlador (o la vista que
// implemente IVista) copia el estado del modelo a estas estructuras y se
// las entrega a PantallaJuego. Asi la parte grafica no depende de como
// los demas integrantes implementen la logica, y se puede probar sola.

enum class TipoVehiculo { Carro, Bus };

enum class Direccion { Arriba, Abajo, Izquierda, Derecha };

enum class TipoMensaje {
    Aviso,     // mensaje temporal: "Movimiento no permitido", "Ese vehiculo no existe"...
    Victoria,  // pantalla final de victoria
    Derrota    // pantalla final de derrota
};

struct DatosVehiculo {
    int id = 0;
    TipoVehiculo tipo = TipoVehiculo::Carro;
    std::string color;              // "ROJO", "Azul", "verde"... (no importan mayusculas)
    int x = 0;                      // columna de la primera celda
    int y = 0;                      // fila de la primera celda
    Direccion direccion = Direccion::Arriba;
    int largo = 2;                  // celdas que ocupa
    int capacidad = 4;
    int ocupados = 0;
};

struct DatosZona {
    int numero = 0;
    bool ocupada = false;
    DatosVehiculo vehiculo;         // solo se usa si ocupada == true
};

struct DatosFilas {
    std::vector<std::string> rotatoria;  // un color por puesto; "" = puesto vacio
    int posicionEmbarque = 0;
    int cantidadEstatica = 0;            // pasajeros que siguen esperando en la fila estatica
};

// Un grupo de pasajeros del mismo color y cuantos faltan por subir a un vehiculo.
struct DatosGrupo {
    std::string color;
    int faltan = 0;
};

struct EstadoGrafico {
    int filas = 6;
    int columnas = 6;
    std::vector<DatosVehiculo> vehiculos;  // vehiculos que siguen en el tablero
    std::vector<DatosZona> zonas;          // las 4 zonas de parqueo
    DatosFilas filasPasajeros;
    std::vector<DatosGrupo> grupos;        // pasajeros que faltan por color
};

// Conversiones desde el formato de los niveles .txt ("ARRIBA", "BUS", ...)
// y desde la orientacion entera de Vehiculo (1=arriba, 2=abajo, 3=izquierda, 4=derecha).
Direccion direccionDesdeTexto(const std::string& texto);
Direccion direccionDesdeEntero(int orientacion);
TipoVehiculo tipoDesdeTexto(const std::string& texto);
bool esHorizontal(Direccion direccion);
