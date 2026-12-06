#include "Tablero.h"
#include "ZonaParqueo.h"
#include <stdexcept>
//#include <vector>

Tablero::Tablero(int filas, int columnas) {
     this -> filas=filas;
     this -> columnas=columnas;
     grid.assign(filas, std::vector<Vehiculo*>(columnas, nullptr)); 
}

int Tablero::getFilas() const {
     return filas; 
}
int Tablero::getColumnas() const {
     return columnas; 
}

void Tablero::addVehiculoGrid(const std::vector<Vehiculo*> &vehiculos){// ubicara cada elemento en el tablero.
    for (Vehiculo* v : vehiculos) {
        int i= v->getPositionX();
        int j= v->getPositionY();
        int largo= v->getLargo();
        int orientacion= v->getOrientacion();
        int ifinal=0;
        int jfinal=0;

        switch (orientacion) {// calcula la pos de la cola de cada vehiculo
            case 1: 
               ifinal=i+(largo-1); 
               break;
            case 2: 
               ifinal=i-(largo-1);
               break;
            case 3: 
               jfinal=j+(largo-1);
               break;
            case 4: 
               jfinal=j-(largo-1);
               break;
            default: throw std::invalid_argument("Orientacion invalida.");
        }

        if (i < 0 || i >= filas || j < 0 || j >= columnas ||
            ifinal < 0 || ifinal >= filas || jfinal < 0 || jfinal >= columnas) {//valida que tanto la pos de la cabeza como la de la cola del vehiculo 
            throw std::invalid_argument("Posicion afuera del tablero.");        //esten dentro del tab
        }
        else {
            for (int it = 0; it < largo; it++) {//valida si esta libre cada pos del vehiculo 
                int posx = i, posy = j;
                switch (orientacion) {
                    case 1: 
                         posx=i+it;
                         break;
                    case 2: 
                         posx=i-it;
                         break;
                    case 3: 
                         posy=j+it; 
                         break;
                    case 4: 
                         posy=j-it;
                         break;
                }
                if (grid[posx][posy] != nullptr) {
                    throw std::invalid_argument("Pos del tablero ocupada.");
                }
            }

            switch (orientacion) {
                case 1:
                    for (int it = 0; it < largo; it++) {
                        grid[i+it][j] = v;
                    }
                    break;
                case 2:
                    for (int it = 0; it < largo; it++) {
                        grid[i-it][j] = v;
                    }
                    break;
                case 3:
                    for (int it = 0; it < largo; it++) {
                        grid[i][j+it] = v;
                    }
                    break;
                case 4:
                    for (int it = 0; it < largo; it++) {
                        grid[i][j-it] = v;
                    }
                    break;
            }
        }
    }
}

void Tablero::avanceVehiculo(const Vehiculo* v){
     if (puedeMover(v)){

     }
}
//bool Tablero::hayColision(const Vehiculo* v) const{} innecesario, ya puedeMover detecta colisiones


bool Tablero::puedeMover(const Vehiculo* v){//depende del vehiculo que solicite la accion
     int orientacion= v->getOrientacion();
     int i= v->getPositionX();
     int j= v->getPositionY();
     if  (orientacion==1){
          if (grid[i-1][j]==nullptr){
               return true;
          }
          else {
               return false;
          }
     }
     else if (orientacion==2){
          if (grid[i+1][j]==nullptr){
               return true;
          }
          else {
               return false;
          }
     }
     else if (orientacion==3){
          if (grid[i][j-1]==nullptr){
               return true;
          }
          else {
               return false;
          }
     }
     else if (orientacion==4){
          if (grid[i][j+1]==nullptr){
               return true;
          }
          else {
               return false;
          }
     }                                         
}                                             // o se analiza segun el vehiculo en el que se realiza el click                                                                  
         


void Tablero::eliminarVehiculo(const Vehiculo* v){ //if puedeMover es true, se realiza en el mismo vehiculo seleccionado eliminarVehiculo para sacarlo del tablero
     for (auto& fila : grid)                      // y luego deberia realizarse ocupar de zonaParqueo
     for (auto& columna : fila)
        if (columna==v) {
          columna = nullptr;
        }                                             
}                                  

//bool Tablero::estaFuera(const Vehiculo* v) const{}//valida la posicion de cada elemento del vector, innecesario 
                                                  //ya se valida en addVehiculoGrid
