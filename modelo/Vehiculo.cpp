#include "Vehiculo.h"

Vehiculo::Vehiculo(int _orientacion, std::string _color, double _posX, double _posY, double _largo, double _ancho){
    orientacion=_orientacion;
    color=_color;
    posX=_posX;
    posY=_posY;
    largo=_largo;
    ancho=_ancho;
}


void Vehiculo::mover(bool confirmacion){

}

bool Vehiculo::estaLleno(){

}

double Vehiculo::getPositionX() const{
    return posX ;
}

double Vehiculo::getPositionY() const{
    return posY ;
}

double Vehiculo::getLargo() const{
    return largo;
}

double Vehiculo::getAncho() const{
    return ancho;
}

std::string Vehiculo::getColor() const{
    return color;
}

int Vehiculo::getOrientacion() const{
    return orientacion;
}

void Vehiculo::setPositionX(double nuevaPosX){
    this-> posX=nuevaPosX;
}

void Vehiculo::setPositionY(double nuevaPosY){
    this-> posY=nuevaPosY;
}

void Vehiculo::subirPasajeros(Pasajero &pasajero){

}  

