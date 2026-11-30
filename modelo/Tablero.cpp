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
    for (Vehiculo* v:vehiculos) {
          int i= v->getPositionX();
          int j= v->getPositionY();
          if (filas<i||i<0||j<0||columnas<j){
               throw std::invalid_argument("Posicion afuera del tablero.");
          }
          else {
               int largo= v->getLargo();
               int orientacion= v->getOrientacion();
               if (largo==3){
                    switch (orientacion){
                    case 1:
                         for (int it=0; it<3; it++){
                              grid[i-it][j]=v;
                         }
                         break;
                    case 2:
                         for (int it=0; it<3; it++){
                              grid[i+it][j]=v;
                         }
                         break;
                    case 3:
                         for (int it=0; it<3; it++){
                              grid[i][j+it]=v;
                         }
                         break;
                    case 4:
                         for (int it=0; it<3; it++){
                              grid[i][j-it]=v;
                         }
                         break;
                    }
               }
               else {
                    switch (orientacion){
                    case 1:
                         for (int it=0; it<2; it++){
                              grid[i-it][j]=v;
                         }
                         break;
                    case 2:
                         for (int it=0; it<2; it++){
                              grid[i+it][j]=v;
                         }
                         break;
                    case 3:
                         for (int it=0; it<2; it++){
                              grid[i][j+it]=v;
                         }
                         break;
                    case 4:
                         for (int it=0; it<2; it++){
                              grid[i][j-it]=v;
                         }
                         break;
                    }
               }
          }
    }            
}


//bool Tablero::hayColision(const Vehiculo* v) const{} innecesario, ya puedeMover detecta colisiones


bool Tablero::puedeMover(const Vehiculo* v){//depende del vehiculo que solicite la accion
     int orientacion= v->getOrientacion();
     int posx= v->getPositionX();
     int posy= v->getPositionY();
     if  (orientacion==1){
          if (grid[posx-1][posy]==nullptr){
               return true;
          }
          else {
               return false;
          }
     }
     else if (orientacion==2){
          if (grid[posx+1][posy]==nullptr){
               return true;
          }
          else {
               return false;
          }
     }
     else if (orientacion==3){
          if (grid[posx][posy-1]==nullptr){
               return true;
          }
          else {
               return false;
          }
     }
     else if (orientacion==4){
          if (grid[posx][posy+1]==nullptr){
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
