#pragma once
#include "entidad.h"
#include "arma.h"

class NaveJugador : public Entidad {
    private:
    Arma arma;
    
    public:
    NaveJugador() : Entidad(Vector2D(30, 19), 3), arma(5) {
    }

    void mover(int direccion) {
    if (direccion != -1 && direccion != 1) {
        return;
    }
    Vector2D nuevaPosicion = getPosicion() + Vector2D(direccion, 0);
    if (nuevaPosicion.getX() >= 0 && nuevaPosicion.getX() < 60) {
        setPosicion(nuevaPosicion);
    }}

    bool puedeDisparar(int fotogramaActual) const {
    return arma.puedeDisparar(fotogramaActual);
    }
    void registrarDisparo(int fotogramaActual) {
    arma.registrarDisparo(fotogramaActual);
    }

    void dibujar(Grilla<char>& pantalla) const override {
    Vector2D posicion = getPosicion();
    pantalla.at(posicion.getX(), posicion.getY()) = 'A';
    }
};