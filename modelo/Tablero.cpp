#include "Tablero.h"
//#include <vector>

Tablero::Tablero(int filas, int columnas) {
     this -> filas=filas;
     this -> columnas=columnas;
     grid.assign(filas, std::vector<int>(columnas, 0)); 
}

int Tablero::getFilas() const {
     return filas; 
}
int Tablero::getColumnas() const {
     return columnas; 
}

bool Tablero::agregarVehiculo(Vehiculo* v){//recorrera el vector, obtendra la pos de cada elemento,
                                        // ubicara cada elemento en el tablero.

}

bool Tablero::hayColision(const Vehiculo* v) const{

}
//bool Tablero::puedeMover(const Vehiculo* v){}

Vehiculo* Tablero::puedeMover(bool confirmacionMov){

}

bool Tablero::estaFuera(const Vehiculo* v) const{//valida la posicion de cada elemento del vector

}
