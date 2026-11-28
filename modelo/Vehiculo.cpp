#include "Vehiculo.h"
#include "Tablero.h"

Vehiculo::Vehiculo(int _orientacion, std::string _color, int _posX, int _posY, double _largo, double _ancho)
    :abordo(0), orientacion(_orientacion), color(_color), posX(_posX), posY(_posY), largo(_largo), ancho(_ancho) {

}

//void Vehiculo::mover(bool confirmacion){}

bool Vehiculo::estaLleno(){
    if (abordo==this->getCapacidad()){
        return true;
    }
    else {
        return false;
    }
}

int Vehiculo::getPositionX() const{
    return posX ;
}

int Vehiculo::getPositionY() const{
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

void Vehiculo::setAbordo(){
    abordo++;
}

void Vehiculo::subirPasajeros(Pasajero &pasajero){
    if (pasajero.getColor()==color){
        this->setAbordo();
    }
}  

