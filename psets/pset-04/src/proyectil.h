#pragma once
#include "entidad.h"

class Proyectil : public Entidad {
    private:
    bool delJugador;

    public:
    Proyectil(Vector2D posicion, bool delJugador)
    : Entidad(posicion, 1) {
    this->delJugador = delJugador;
    }

    bool getDelJugador() const {
    return delJugador;
    }
    
    void mover() {
    int direccion;
    if (delJugador) {
        direccion = -1;
    } else {
        direccion = 1;
    }
    setPosicion(getPosicion() + Vector2D(0, direccion));
    }

    bool fueraDelCampo() const {
    Vector2D posicion = getPosicion();
    return posicion.getX() < 0 ||
           posicion.getX() >= 60 ||
           posicion.getY() < 0 ||
           posicion.getY() >= 20;
        }

    
    void dibujar(Grilla<char>& pantalla) const override {
    if (fueraDelCampo()) {
        return;
    }
    Vector2D posicion = getPosicion();
    if (delJugador) {
        pantalla.at(posicion.getX(), posicion.getY()) = '|';
    } else {
        pantalla.at(posicion.getX(), posicion.getY()) = '!';
    }}

};