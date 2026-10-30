#ifndef VEHICULO_H
#define VEHICULO_H
#include <string>
#include "Pasajero.h"

class Vehiculo {
    private: 
        int capacidad, orientacion; //orientacion: up=1, down=2, left=3, right=4
        std::string color;
        double posX, posY, largo, ancho;
        
    public: 
        Vehiculo(int _orientacion, std::string _color, double _posX, double _posY, double _largo, double _ancho);
        void mover(bool confirmacion);//va aqui o es responsabilidad del tablero mover sus elementos?
        bool estaLleno();
        void subirPasajeros(Pasajero &pasajero);
        //void desaparecer(bool lleno); funcion de Tablero, Tablero es quien se encarga
        //de "desaparecer o borrar elementos que esten en el 
        //void Vehiculo::desaparecer(bool lleno){}
        //bool puedeMover(); funcion de Tablero, Tablero conoce como se distribuyen los elementos 
        // en sus limites

        virtual int getCapacidad () const=0;
        double getPositionX() const;
        double getPositionY() const;
        double getLargo() const;
        double getAncho() const;
        std::string getColor() const;
        int getOrientacion() const;

        void setPositionX(double nuevaPosX);
        void setPositionY(double nuevaPosY);

};

#endif 