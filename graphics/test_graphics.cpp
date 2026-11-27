// DEMO de la parte grafica.
//
// OJO: la "logica" de este archivo es FALSA y solo sirve para probar los graficos.
// Las reglas reales (si un movimiento es valido, cuando se gana o se pierde)
// las implementan el Controlador y el modelo; la vista solo dibuja lo que le dicen.
//
// Uso:
//   ./test_graphics               -> demo interactiva
//   ./test_graphics --capturas d  -> guarda imagenes de ejemplo en la carpeta d (sin interaccion)
//
// En la demo: elige un vehiculo (clic o numero + Enter) y se "estaciona" en una zona libre.
// Cada vez que estacionas, los vehiculos que ya estaban reciben pasajeros y,
// si se llenan, se van y liberan su zona.
// Escribe 0 para ver la pantalla de derrota. Saca todos los vehiculos del tablero
// para ver la de victoria.

#include "PantallaJuego.h"
#include "Recursos.h"
#include <algorithm>
#include <string>

namespace {

DatosVehiculo vehiculo(int id, TipoVehiculo tipo, const std::string& color, int x, int y,
                       Direccion direccion, int largo, int capacidad) {
    DatosVehiculo v;
    v.id = id;
    v.tipo = tipo;
    v.color = color;
    v.x = x;
    v.y = y;
    v.direccion = direccion;
    v.largo = largo;
    v.capacidad = capacidad;
    return v;
}

EstadoGrafico estadoInicial() {
    EstadoGrafico estado;
    estado.filas = 6;
    estado.columnas = 6;
    estado.vehiculos = {
        vehiculo(1, TipoVehiculo::Carro, "ROJO",     1, 0, Direccion::Arriba,    2, 4),
        vehiculo(2, TipoVehiculo::Carro, "AZUL",     3, 2, Direccion::Derecha,   2, 4),
        vehiculo(3, TipoVehiculo::Bus,   "VERDE",    0, 3, Direccion::Abajo,     3, 6),
        vehiculo(4, TipoVehiculo::Carro, "AMARILLO", 4, 4, Direccion::Izquierda, 2, 4),
        vehiculo(5, TipoVehiculo::Bus,   "MORADO",   2, 5, Direccion::Derecha,   3, 6),
    };
    for (int i = 1; i <= 4; i++) {
        DatosZona zona;
        zona.numero = i;
        estado.zonas.push_back(zona);
    }
    estado.filasPasajeros.rotatoria = {"ROJO", "AZUL", "VERDE", "ROJO", "MORADO"};
    estado.filasPasajeros.posicionEmbarque = 0;
    estado.filasPasajeros.cantidadEstatica = 19;
    return estado;
}

// Logica FALSA: saca el vehiculo del tablero y lo pone en la primera zona libre.
bool estacionarDemo(EstadoGrafico& estado, int id, std::string& mensaje) {
    auto it = std::find_if(estado.vehiculos.begin(), estado.vehiculos.end(),
                           [id](const DatosVehiculo& v) { return v.id == id; });
    if (it == estado.vehiculos.end()) {
        mensaje = "El vehículo " + std::to_string(id) + " no existe";
        return false;
    }
    auto zona = std::find_if(estado.zonas.begin(), estado.zonas.end(),
                             [](const DatosZona& z) { return !z.ocupada; });
    if (zona == estado.zonas.end()) {
        mensaje = "Movimiento no permitido: no hay zonas libres";
        return false;
    }
    zona->ocupada = true;
    zona->vehiculo = *it;
    zona->vehiculo.ocupados = it->capacidad / 2;
    mensaje = "Vehículo " + std::to_string(id) + " estacionado en P" + std::to_string(zona->numero);
    estado.vehiculos.erase(it);

    auto& fila = estado.filasPasajeros;
    fila.posicionEmbarque = (fila.posicionEmbarque + 1) % static_cast<int>(fila.rotatoria.size());
    fila.cantidadEstatica = std::max(0, fila.cantidadEstatica - 3);
    return true;
}

// Logica FALSA: los vehiculos estacionados reciben pasajeros; los que se llenan
// se van y liberan su zona (como en la HU-06). Devuelve cuantos se fueron.
int abordarDemo(EstadoGrafico& estado) {
    int salieron = 0;
    for (DatosZona& zona : estado.zonas) {
        if (!zona.ocupada)
            continue;
        DatosVehiculo& v = zona.vehiculo;
        v.ocupados = std::min(v.capacidad, v.ocupados + v.capacidad / 2);
        if (v.ocupados == v.capacidad) {
            zona.ocupada = false;
            salieron++;
        }
    }
    return salieron;
}

int demoInteractiva() {
    PantallaJuego pantalla;
    EstadoGrafico estado = estadoInicial();
    pantalla.actualizar(estado);

    while (pantalla.estaAbierta()) {
        int id = pantalla.pedirSeleccion();
        if (id < 0)
            break;  // cerraron la ventana
        if (id == 0) {
            pantalla.mostrarMensaje(TipoMensaje::Derrota, "El tráfico quedó bloqueado");
            pantalla.esperarCierre();
            break;
        }
        std::string mensaje;
        bool existe = std::any_of(estado.vehiculos.begin(), estado.vehiculos.end(),
                                  [id](const DatosVehiculo& v) { return v.id == id; });
        int salieron = existe ? abordarDemo(estado) : 0;
        estacionarDemo(estado, id, mensaje);
        if (salieron > 0)
            mensaje += salieron == 1 ? " (un vehículo lleno salió)" : " (salieron vehículos llenos)";
        pantalla.actualizar(estado);
        pantalla.mostrarMensaje(TipoMensaje::Aviso, mensaje);

        if (estado.vehiculos.empty()) {
            pantalla.mostrarMensaje(TipoMensaje::Victoria, "Todos los pasajeros abordaron");
            pantalla.esperarCierre();
        }
    }
    return 0;
}

int generarCapturas(const std::string& carpeta) {
    PantallaJuego pantalla;
    EstadoGrafico estado = estadoInicial();
    std::string mensaje;
    bool ok = true;

    pantalla.actualizar(estado);
    ok &= pantalla.capturar(carpeta + "/1_inicial.png");

    estacionarDemo(estado, 1, mensaje);
    estacionarDemo(estado, 3, mensaje);
    pantalla.actualizar(estado);
    pantalla.mostrarMensaje(TipoMensaje::Aviso, "Movimiento no permitido");
    ok &= pantalla.capturar(carpeta + "/2_aviso.png");

    pantalla.mostrarMensaje(TipoMensaje::Derrota, "El tráfico quedó bloqueado");
    ok &= pantalla.capturar(carpeta + "/3_derrota.png");

    PantallaJuego otra;
    EstadoGrafico final = estadoInicial();
    for (int id : {2, 4, 5, 1})
        estacionarDemo(final, id, mensaje);
    otra.actualizar(final);
    otra.mostrarMensaje(TipoMensaje::Victoria, "Todos los pasajeros abordaron");
    ok &= otra.capturar(carpeta + "/4_victoria.png");

    return ok ? 0 : 1;
}

}

int main(int argc, char* argv[]) {
    // Las texturas y la fuente se buscan relativas a la carpeta graphics/.
    // Si ejecutas desde la raiz del repositorio, usa "graphics/".
    Recursos::setCarpeta("./");

    if (argc >= 3 && std::string(argv[1]) == "--capturas")
        return generarCapturas(argv[2]);
    return demoInteractiva();
}
