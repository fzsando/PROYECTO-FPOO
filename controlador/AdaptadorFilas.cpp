#include "AdaptadorFilas.h"

DatosFilas AdaptadorFilas::convertir(const FilaRotatoria& rotatoria,
                                     const FilaEstatica& estatica) {
    DatosFilas datos;
    datos.rotatoria = rotatoria.colores();
    datos.posicionEmbarque = rotatoria.getPosicionEmbarque();
    datos.cantidadEstatica = estatica.cantidad();
    return datos;
}
