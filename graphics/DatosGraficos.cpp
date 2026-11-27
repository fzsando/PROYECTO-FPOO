#include "DatosGraficos.h"
#include "Colores.h"

Direccion direccionDesdeTexto(const std::string& texto) {
    std::string t = Colores::normalizar(texto);
    if (t == "ABAJO") return Direccion::Abajo;
    if (t == "IZQUIERDA") return Direccion::Izquierda;
    if (t == "DERECHA") return Direccion::Derecha;
    return Direccion::Arriba;
}

Direccion direccionDesdeEntero(int orientacion) {
    switch (orientacion) {
        case 2: return Direccion::Abajo;
        case 3: return Direccion::Izquierda;
        case 4: return Direccion::Derecha;
        default: return Direccion::Arriba;
    }
}

TipoVehiculo tipoDesdeTexto(const std::string& texto) {
    return Colores::normalizar(texto) == "BUS" ? TipoVehiculo::Bus : TipoVehiculo::Carro;
}

bool esHorizontal(Direccion direccion) {
    return direccion == Direccion::Izquierda || direccion == Direccion::Derecha;
}
