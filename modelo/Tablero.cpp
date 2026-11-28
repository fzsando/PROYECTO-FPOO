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

bool Tablero::addVehiculoVector(Vehiculo* v){
     vehiculos.push_back(v);
}
     
bool Tablero::addVehiculoGrid(const vector<Vehiculo*> &vehiculos){// ubicara cada elemento en el tablero.
    for (Vehiculo* v:vehiculos) {
          if (filas<v->getPositionX()||columnas<v->getPositionY()){
               throw std::invalid_argument("Posicion afuera del tablero.");
          }
          else {
               int i= v->getPositionX();
               int j= v->getPositionY();
               grid[i][j]=v;
          }
    }            
}


//bool Tablero::hayColision(const Vehiculo* v) const{} innecesario, ya puedeMover detecta colisiones


bool Tablero::puedeMover(const Vehiculo* v){//depende del vehiculo que solicite la accion
     int orientacion= v->getOrientacion();
     int posx= v->getPositionX();
     int posy= v->getPositionY();
     if  (orientacion==1){
          if (grid[posx][posy-1]==0){
               return true;
          }
          else {
               return false;
          }
     }
     else if (orientacion==2){
          if (grid[posx][posy++]==0){
               return true;
          }
          else {
               return false;
          }
     }
     else if (orientacion==3){
          if (grid[posx-1][posy]==0){
               return true;
          }
          else {
               return false;
          }
     }
     else if (orientacion==4){
          if (grid[posx+1][posy]==0){
               return true;
          }
          else {
               return false;
          }
     }                                         
}                                             // o se analiza segun el vehiculo en el que se realiza el click                                                                  
                           

void Tablero::eliminarVehiculo(const Vehiculo* v){ //if puedeMover es true, se realiza en el mismo vehiculo seleccionado eliminarVehiculo para sacarlo del tablero
                                                  // y luego deberia realizarse ocupar de zonaParqueo
     grid[v->getPositionX()][v->getPositionY()]=nullptr;
}                                  
          
//bool Tablero::estaFuera(const Vehiculo* v) const{}//valida la posicion de cada elemento del vector, innecesario 
                                                  //ya se valida en addVehiculoGrid
