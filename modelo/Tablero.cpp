#include "Tablero.h"
#include <stdexcept>

Tablero::Tablero(int filas, int columnas) : filas(filas), columnas(columnas) {
    grid.assign(filas, std::vector<Vehiculo*>(columnas, nullptr));
}

Tablero::~Tablero() {
    for (Vehiculo* v : listaVehiculos.getVvehiculos()) {
        delete v;
    }
}

int Tablero::getFilas() const {
    return filas;
}

int Tablero::getColumnas() const {
    return columnas;
}

const std::vector<Vehiculo*>& Tablero::getVehiculos() const {
    return const_cast<Vvehiculos&>(listaVehiculos).getVvehiculos();
}

void Tablero::colocarEnGrid(Vehiculo* v) {
    if (v == nullptr) return;
    int x = v->getPositionX();
    int y = v->getPositionY();
    int largo = v->getLargo();
    int orientacion = v->getOrientacion();
    bool horizontal = (orientacion == 3 || orientacion == 4);

    for (int it = 0; it < largo; it++) {
        int cx = x + (horizontal ? it : 0);
        int cy = y + (horizontal ? 0 : it);
        if (cx < 0 || cx >= columnas || cy < 0 || cy >= filas) {
            throw std::invalid_argument("Posicion afuera del tablero.");
        }
        if (grid[cy][cx] != nullptr && grid[cy][cx] != v) {
            throw std::invalid_argument("Pos del tablero ocupada.");
        }
        grid[cy][cx] = v;
    }
}

void Tablero::quitarDeGrid(const Vehiculo* v) {
    for (auto& fila : grid) {
        for (auto& celda : fila) {
            if (celda == v) {
                celda = nullptr;
            }
        }
    }
}

void Tablero::agregarVehiculo(Vehiculo* v) {
    if (v == nullptr) return;
    colocarEnGrid(v);
    listaVehiculos.addVehiculoVector(v);
}

void Tablero::addVehiculoGrid(const std::vector<Vehiculo*>& vehiculos) {
    for (Vehiculo* v : vehiculos) {
        agregarVehiculo(v);
    }
}

bool Tablero::puedeMover(const Vehiculo* v) {
    if (v == nullptr) return false;
    int orientacion = v->getOrientacion();
    int x = v->getPositionX();
    int y = v->getPositionY();
    int largo = v->getLargo();

    int nx = x, ny = y;
    if (orientacion == 1) ny -= 1;
    else if (orientacion == 2) ny += largo;
    else if (orientacion == 3) nx -= 1;
    else if (orientacion == 4) nx += largo;

    if (nx < 0 || ny < 0 || nx >= columnas || ny >= filas) {
        return true;
    }
    return grid[ny][nx] == nullptr;
}

void Tablero::avanceVehiculo(const Vehiculo* v) {
    if (v == nullptr || !puedeMover(v)) return;
    Vehiculo* mutableV = const_cast<Vehiculo*>(v);
    int orientacion = mutableV->getOrientacion();
    int dx = (orientacion == 4) ? 1 : (orientacion == 3) ? -1 : 0;
    int dy = (orientacion == 2) ? 1 : (orientacion == 1) ? -1 : 0;

    quitarDeGrid(mutableV);
    mutableV->setPositionX(mutableV->getPositionX() + dx);
    mutableV->setPositionY(mutableV->getPositionY() + dy);
    colocarEnGrid(mutableV);
}

void Tablero::eliminarVehiculo(const Vehiculo* v) {
    quitarDeGrid(v);
    listaVehiculos.eliminarVehiculo(const_cast<Vehiculo*>(v));
}

bool Tablero::tieneSalidaPosible() const {
    const std::vector<Vehiculo*>& vehs = const_cast<Vvehiculos&>(listaVehiculos).getVvehiculos();
    if (vehs.empty()) return false;

    std::vector<std::vector<const Vehiculo*>> simGrid(filas, std::vector<const Vehiculo*>(columnas, nullptr));
    std::vector<const Vehiculo*> pendientes;

    for (Vehiculo* v : vehs) {
        if (v == nullptr) continue;
        pendientes.push_back(v);
        int x = v->getPositionX();
        int y = v->getPositionY();
        int largo = v->getLargo();
        int orientacion = v->getOrientacion();
        bool horizontal = (orientacion == 3 || orientacion == 4);
        for (int k = 0; k < largo; k++) {
            int cx = x + (horizontal ? k : 0);
            int cy = y + (horizontal ? 0 : k);
            if (cx >= 0 && cx < columnas && cy >= 0 && cy < filas) {
                simGrid[cy][cx] = v;
            }
        }
    }

    bool progreso = true;
    while (progreso && !pendientes.empty()) {
        progreso = false;
        for (size_t i = 0; i < pendientes.size(); i++) {
            const Vehiculo* v = pendientes[i];
            int orientacion = v->getOrientacion();
            int dx = (orientacion == 4) ? 1 : (orientacion == 3) ? -1 : 0;
            int dy = (orientacion == 2) ? 1 : (orientacion == 1) ? -1 : 0;
            bool horizontal = (orientacion == 3 || orientacion == 4);
            int largo = v->getLargo();

            int curX = v->getPositionX();
            int curY = v->getPositionY();
            bool puedeSalir = false;

            while (true) {
                int nx = curX + dx;
                int ny = curY + dy;
                bool fuera = false;
                bool choca = false;

                for (int k = 0; k < largo; k++) {
                    int cx = nx + (horizontal ? k : 0);
                    int cy = ny + (horizontal ? 0 : k);
                    if (cx < 0 || cy < 0 || cx >= columnas || cy >= filas) {
                        fuera = true;
                    } else if (simGrid[cy][cx] != nullptr && simGrid[cy][cx] != v) {
                        choca = true;
                    }
                }

                if (fuera) {
                    puedeSalir = true;
                    break;
                }
                if (choca) {
                    break;
                }
                curX = nx;
                curY = ny;
            }

            if (puedeSalir) {
                for (auto& fila : simGrid) {
                    for (auto& celda : fila) {
                        if (celda == v) celda = nullptr;
                    }
                }
                pendientes.erase(pendientes.begin() + i);
                progreso = true;
                break;
            }
        }
    }

    return pendientes.size() < vehs.size();
}

int Tablero::moverVehiculo(int id, bool hayZonaLibre, Vehiculo*& saliente) {
    saliente = nullptr;
    Vehiculo* v = nullptr;
    for (Vehiculo* item : listaVehiculos.getVvehiculos()) {
        if (item != nullptr && item->getId() == id) {
            v = item;
            break;
        }
    }
    if (v == nullptr) return 0;

    int orientacion = v->getOrientacion();
    int dx = (orientacion == 4) ? 1 : (orientacion == 3) ? -1 : 0;
    int dy = (orientacion == 2) ? 1 : (orientacion == 1) ? -1 : 0;
    bool horizontal = (orientacion == 3 || orientacion == 4);
    int largo = v->getLargo();

    int curX = v->getPositionX();
    int curY = v->getPositionY();
    int pasos = 0;
    bool llegaAlBorde = false;

    while (true) {
        int nx = curX + dx;
        int ny = curY + dy;
        bool fuera = false;
        bool choca = false;

        for (int k = 0; k < largo; k++) {
            int cx = nx + (horizontal ? k : 0);
            int cy = ny + (horizontal ? 0 : k);
            if (cx < 0 || cy < 0 || cx >= columnas || cy >= filas) {
                fuera = true;
            } else if (grid[cy][cx] != nullptr && grid[cy][cx] != v) {
                choca = true;
            }
        }

        if (fuera) {
            llegaAlBorde = true;
            break;
        }
        if (choca) {
            break;
        }

        curX = nx;
        curY = ny;
        pasos++;
    }

    if (llegaAlBorde) {
        if (pasos > 0) {
            quitarDeGrid(v);
            v->setPositionX(curX);
            v->setPositionY(curY);
            colocarEnGrid(v);
        }
        if (!hayZonaLibre) {
            return 3;
        }
        eliminarVehiculo(v);
        saliente = v;
        return 4;
    }

    if (pasos == 0) {
        return 1;
    }

    quitarDeGrid(v);
    v->setPositionX(curX);
    v->setPositionY(curY);
    colocarEnGrid(v);
    return 2;
}