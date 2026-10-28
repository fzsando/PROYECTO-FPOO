#include "Tablero.h"

Tablero::Tablero(int filas, int columnas) {
    this->filas=filas;
    this->columnas=columnas; 
}

int Tablero::getFilas() const {
     return filas; 
}
int Tablero::getColumnas() const {
     return columnas; 
}

bool Tablero::agregarVehiculo(Vehiculo* v){

}

bool Tablero::hayColision(const Vehiculo* v) const{

}
bool Tablero::moverVehiculo(int id){

}
bool Tablero::estaFuera(const Vehiculo* v) const{

}
