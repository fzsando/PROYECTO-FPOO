#ifndef VISTAGRAFICA_H
#define VISTAGRAFICA_H

#include "IVista.h"
#include "../graphics/PantallaJuego.h"
#include <string>
#include <vector>

class VistaGrafica : public IVista {
private:
    PantallaJuego pantalla;
    EstadoGrafico estado;
    std::vector<std::string> coloresNivel;

    void registrarColor(const std::string& color);
    void recalcularGrupos();

public:
    VistaGrafica();

    void reiniciarNivel() override;
    void mostrarTablero(Tablero& t) override;
    void mostrarFilas(FilaEstatica& e, FilaRotatoria& r) override;
    void mostrarZonas(ZonaParqueo z[]) override;
    void mostrarMensaje(std::string m) override;
    int pedirSeleccion() override;

    void actualizarPantalla() override;
    void pausar(float segundos) override;
    void mostrarVictoria(std::string m) override;
    void mostrarDerrota(std::string m) override;
    bool estaActiva() const override;
};

#endif