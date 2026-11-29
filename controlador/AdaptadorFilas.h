#ifndef ADAPTADORFILAS_H
#define ADAPTADORFILAS_H

#include "../graphics/DatosGraficos.h"
#include "../modelo/FilaRotatoria.h"
#include "../modelo/FilaEstatica.h"

// Traduce el estado real de las filas al formato que dibuja la parte gráfica.
class AdaptadorFilas {
public:
    static DatosFilas convertir(const FilaRotatoria& rotatoria,
                                const FilaEstatica& estatica);
};

#endif
