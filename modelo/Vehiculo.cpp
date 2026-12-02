#include "Vehiculo.h"
#include "Tablero.h"

Vehiculo::Vehiculo(int _orientacion, std::string _color, int _posX, int _posY,
                   int _largo, int _ancho, int _id, int _capacidad)
    : id(_id), orientacion(_orientacion), color(_color), posX(_posX), posY(_posY),
      largo(_largo), ancho(_ancho), capacidad(_capacidad), abordo(0) {

}

Vehiculo::~Vehiculo() {}

//void Vehiculo::mover(bool confirmacion){}

bool Vehiculo::estaLleno() const{
    return abordo >= this->getCapacidad();
}

int Vehiculo::getCapacidad() const{
    return capacidad;
}

int Vehiculo::getId() const{
    return id;
}

int Vehiculo::getOcupados() const{
    return abordo;
}

int Vehiculo::getPositionX() const{
    return posX ;
}

int Vehiculo::getPositionY() const{
    return posY ;
}

int Vehiculo::getLargo() const{
    return largo;
}

int Vehiculo::getAncho() const{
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

bool Vehiculo::subirPasajeros(const Pasajero &pasajero){
    if (pasajero.getColor()==color && !estaLleno()){
        this->setAbordo();
        return true;
    }
    return false;
}  

