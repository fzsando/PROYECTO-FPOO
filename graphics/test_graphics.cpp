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
// En la demo: elige un vehiculo (clic o numero + Enter). Avanza recto hasta chocar
// o hasta salir del tablero; si sale, se estaciona, suben los pasajeros de su color
// y, cuando se llena, se va. Escribe 0 para ver la pantalla de derrota.

#include "PantallaJuego.h"
#include "Recursos.h"
#include <algorithm>
#include <map>
#include <string>

namespace {

const int capacidadRotatoria = 5;

// ---------------------------------------------------------------------------
// Estado falso de la demo
// ---------------------------------------------------------------------------

struct Demo {
    EstadoGrafico estado;
    std::vector<std::string> pasajeros;  // todos los que faltan, en orden (los primeros 5 = rotatoria)
};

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

// Copia "pasajeros" a lo que la vista necesita: fila rotatoria, fila estatica y grupos.
void sincronizarFilas(Demo& demo) {
    auto& filas = demo.estado.filasPasajeros;
    filas.rotatoria.assign(capacidadRotatoria, "");
    for (int i = 0; i < capacidadRotatoria && i < static_cast<int>(demo.pasajeros.size()); i++)
        filas.rotatoria[i] = demo.pasajeros[i];
    filas.posicionEmbarque = 0;
    filas.cantidadEstatica = std::max(0, static_cast<int>(demo.pasajeros.size()) - capacidadRotatoria);

    for (DatosGrupo& grupo : demo.estado.grupos)
        grupo.faltan = static_cast<int>(std::count(demo.pasajeros.begin(), demo.pasajeros.end(), grupo.color));
}

Demo demoInicial() {
    Demo demo;
    EstadoGrafico& e = demo.estado;
    e.filas = 6;
    e.columnas = 6;
    e.vehiculos = {
        vehiculo(1, TipoVehiculo::Carro, "ROJO",     1, 0, Direccion::Arriba,    2, 4),
        vehiculo(2, TipoVehiculo::Carro, "AZUL",     3, 2, Direccion::Derecha,   2, 4),
        vehiculo(3, TipoVehiculo::Bus,   "VERDE",    0, 3, Direccion::Abajo,     3, 6),
        vehiculo(4, TipoVehiculo::Carro, "AMARILLO", 4, 4, Direccion::Izquierda, 2, 4),
        vehiculo(5, TipoVehiculo::Bus,   "MORADO",   2, 5, Direccion::Derecha,   3, 6),
        vehiculo(6, TipoVehiculo::Carro, "NARANJA",  1, 2, Direccion::Arriba,    2, 4),
    };
    for (int i = 1; i <= 4; i++) {
        DatosZona zona;
        zona.numero = i;
        e.zonas.push_back(zona);
    }
    for (const char* color : {"ROJO", "AZUL", "VERDE", "AMARILLO", "MORADO", "NARANJA"})
        e.grupos.push_back({color, 0});

    // Pasajeros (la suma por color = capacidad de los vehiculos de ese color)
    std::vector<std::string> orden = {
        "ROJO", "AZUL", "ROJO", "VERDE", "NARANJA", "AZUL", "VERDE", "VERDE", "AMARILLO", "ROJO",
        "MORADO", "NARANJA", "MORADO", "AZUL", "VERDE", "AMARILLO", "ROJO", "MORADO", "NARANJA",
        "VERDE", "AMARILLO", "MORADO", "AZUL", "MORADO", "NARANJA", "VERDE", "AMARILLO", "MORADO",
    };
    demo.pasajeros = orden;
    sincronizarFilas(demo);
    return demo;
}

// ---------------------------------------------------------------------------
// Reglas FALSAS (solo para la demo)
// ---------------------------------------------------------------------------

bool celdaOcupada(const EstadoGrafico& e, int cx, int cy, int idIgnorado) {
    for (const DatosVehiculo& v : e.vehiculos) {
        if (v.id == idIgnorado)
            continue;
        for (int i = 0; i < v.largo; i++) {
            int x = v.x + (esHorizontal(v.direccion) ? i : 0);
            int y = v.y + (esHorizontal(v.direccion) ? 0 : i);
            if (x == cx && y == cy)
                return true;
        }
    }
    return false;
}

enum class Resultado { NoExiste, Bloqueado, SeDetuvo, SinZona, Estacionado };

// El vehiculo avanza celda por celda en su direccion hasta chocar o salir del tablero.
Resultado moverDemo(Demo& demo, int id, std::string& mensaje) {
    EstadoGrafico& e = demo.estado;
    auto it = std::find_if(e.vehiculos.begin(), e.vehiculos.end(), [id](const DatosVehiculo& v) { return v.id == id; });
    if (it == e.vehiculos.end()) {
        mensaje = "El vehículo " + std::to_string(id) + " no existe";
        return Resultado::NoExiste;
    }
    DatosVehiculo& v = *it;
    int dx = v.direccion == Direccion::Derecha ? 1 : v.direccion == Direccion::Izquierda ? -1 : 0;
    int dy = v.direccion == Direccion::Abajo ? 1 : v.direccion == Direccion::Arriba ? -1 : 0;

    int pasos = 0;
    bool llegaAlBorde = false;
    while (true) {
        int nx = v.x + dx, ny = v.y + dy;
        bool fuera = false, choca = false;
        for (int i = 0; i < v.largo; i++) {
            int cx = nx + (esHorizontal(v.direccion) ? i : 0);
            int cy = ny + (esHorizontal(v.direccion) ? 0 : i);
            if (cx < 0 || cy < 0 || cx >= e.columnas || cy >= e.filas)
                fuera = true;
            else if (celdaOcupada(e, cx, cy, v.id))
                choca = true;
        }
        if (fuera) { llegaAlBorde = true; break; }
        if (choca) break;
        v.x = nx;
        v.y = ny;
        pasos++;
    }

    if (llegaAlBorde) {
        auto zona = std::find_if(e.zonas.begin(), e.zonas.end(), [](const DatosZona& z) { return !z.ocupada; });
        if (zona == e.zonas.end()) {
            mensaje = "No hay zonas libres: el vehículo no puede salir";
            return Resultado::SinZona;
        }
        zona->ocupada = true;
        zona->vehiculo = v;
        zona->vehiculo.ocupados = 0;
        mensaje = "Vehículo " + std::to_string(id) + " estacionado en P" + std::to_string(zona->numero);
        e.vehiculos.erase(it);
        return Resultado::Estacionado;
    }
    if (pasos == 0) {
        mensaje = "Movimiento no permitido: hay un vehículo en el camino";
        return Resultado::Bloqueado;
    }
    mensaje = "El vehículo " + std::to_string(id) + " se detuvo antes de chocar";
    return Resultado::SeDetuvo;
}

// Suben a los vehiculos estacionados los pasajeros de la rotatoria que coincidan en color.
int abordarDemo(Demo& demo) {
    int subieron = 0;
    bool cambio = true;
    while (cambio) {
        cambio = false;
        int limite = std::min<int>(capacidadRotatoria, static_cast<int>(demo.pasajeros.size()));
        for (int i = 0; i < limite && !cambio; i++) {
            for (DatosZona& zona : demo.estado.zonas) {
                DatosVehiculo& v = zona.vehiculo;
                if (zona.ocupada && v.color == demo.pasajeros[i] && v.ocupados < v.capacidad) {
                    v.ocupados++;
                    demo.pasajeros.erase(demo.pasajeros.begin() + i);  // entra el siguiente de la estatica
                    subieron++;
                    cambio = true;
                    break;
                }
            }
        }
    }
    sincronizarFilas(demo);
    return subieron;
}

// Los vehiculos llenos se van y liberan su zona.
int liberarLlenos(Demo& demo) {
    int salieron = 0;
    for (DatosZona& zona : demo.estado.zonas) {
        if (zona.ocupada && zona.vehiculo.ocupados == zona.vehiculo.capacidad) {
            zona.ocupada = false;
            salieron++;
        }
    }
    return salieron;
}

bool hayDerrota(const Demo& demo) {
    for (const DatosZona& zona : demo.estado.zonas)
        if (!zona.ocupada)
            return false;
    return !demo.pasajeros.empty();  // zonas llenas y abordarDemo ya no pudo subir a nadie
}

// Un turno completo: mover, estacionar, abordar y liberar, actualizando la pantalla en cada paso.
void jugarTurno(PantallaJuego& pantalla, Demo& demo, int id) {
    std::string mensaje;
    Resultado resultado = moverDemo(demo, id, mensaje);
    pantalla.actualizar(demo.estado);  // la vista anima el desplazamiento
    pantalla.mostrarMensaje(TipoMensaje::Aviso, mensaje);
    if (resultado != Resultado::Estacionado)
        return;

    if (abordarDemo(demo) > 0) {
        pantalla.pausa(0.3f);
        pantalla.actualizar(demo.estado);  // asientos ocupados y filas actualizadas
        pantalla.pausa(0.7f);
    }
    if (liberarLlenos(demo) > 0)
        pantalla.actualizar(demo.estado);  // la vista anima la salida de los llenos
}

// ---------------------------------------------------------------------------

int demoInteractiva() {
    PantallaJuego pantalla;
    Demo demo = demoInicial();
    pantalla.actualizar(demo.estado);

    while (pantalla.estaAbierta()) {
        int id = pantalla.pedirSeleccion();
        if (id < 0)
            break;  // cerraron la ventana o presionaron Escape
        if (id == 0) {
            pantalla.mostrarMensaje(TipoMensaje::Derrota, "El tráfico quedó bloqueado");
            pantalla.esperarCierre();
            break;
        }
        jugarTurno(pantalla, demo, id);

        if (demo.pasajeros.empty()) {
            pantalla.mostrarMensaje(TipoMensaje::Victoria, "Todos los pasajeros abordaron");
            pantalla.esperarCierre();
            break;
        } else if (hayDerrota(demo)) {
            pantalla.mostrarMensaje(TipoMensaje::Derrota, "El tráfico quedó bloqueado");
            pantalla.esperarCierre();
            break;
        }
    }
    return 0;
}

int generarCapturas(const std::string& carpeta) {
    bool ok = true;
    {
        PantallaJuego pantalla;
        pantalla.setAnimaciones(false);
        Demo demo = demoInicial();
        pantalla.actualizar(demo.estado);
        ok &= pantalla.capturar(carpeta + "/1_inicial.png");

        jugarTurno(pantalla, demo, 1);
        jugarTurno(pantalla, demo, 4);  // se detiene antes de chocar con el bus 3
        ok &= pantalla.capturar(carpeta + "/2_aviso.png");

        pantalla.mostrarMensaje(TipoMensaje::Derrota, "El tráfico quedó bloqueado");
        ok &= pantalla.capturar(carpeta + "/3_derrota.png");
    }
    {
        PantallaJuego pantalla;
        pantalla.setAnimaciones(false);
        Demo demo = demoInicial();
        for (int id : {1, 6, 3, 2, 4, 5})
            jugarTurno(pantalla, demo, id);
        pantalla.mostrarMensaje(demo.pasajeros.empty() ? TipoMensaje::Victoria : TipoMensaje::Derrota,
                                demo.pasajeros.empty() ? "Todos los pasajeros abordaron" : "La secuencia no gana");
        ok &= pantalla.capturar(carpeta + "/4_victoria.png");
    }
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
