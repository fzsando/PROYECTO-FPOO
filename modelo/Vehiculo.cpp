#include "Vehiculo.h"

double Vehiculo::getPositionX(){
    return posX ;
}

double Vehiculo::getPositionY(){
    return posY ;
}

double Vehiculo::getLargo(){
    return largo;
}

double Vehiculo::getAncho(){
    return ancho;
}

std::string Vehiculo::getColor(){
    return color;
}

int Vehiculo::getOrientacion(){
    return orientacion;
}

void Vehiculo::setPosicionX(double nuevaPosX){
    this-> posX=nuevaPosX;
}

void Vehiculo::setPosicionY(double nuevaPosY){
    this-> posY=nuevaPosY;
}

void Vehiculo::mover(bool confirmacion){

}

bool Vehiculo::puedeMover(){

}

bool Vehiculo::estaLleno(){

}

void Vehiculo::subirPasajeros(Pasajero pasajero){

}  

void Vehiculo::desaparecer(bool lleno){

}
