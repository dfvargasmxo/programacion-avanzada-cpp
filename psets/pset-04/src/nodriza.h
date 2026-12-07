#pragma once
#include "enemigo.h"

class Nodriza : public Enemigo {
    private:
    int direccion;
    
    public:
    Nodriza(Vector2D posicion)
    : Enemigo(posicion, 3, 'N') {
    direccion = 1;
    }

    void mover(int fotogramaActual) override {
    if (fotogramaActual % 3 != 0) {
        return;
    }
    Vector2D posicion = getPosicion();
    Vector2D nuevaPosicion = posicion + Vector2D(direccion, 0);
    if (nuevaPosicion.getX() < 0 || nuevaPosicion.getX() >= 60) {
    direccion = -direccion;
    nuevaPosicion = posicion + Vector2D(direccion, 0);
    }
    setPosicion(nuevaPosicion);
    }

    bool puedeDisparar(int fotogramaActual) const override {
    return fotogramaActual % 15 == 0;
    }

    int getPuntos() const override {
    return 100;
    }

    void dibujar(Grilla<char>& pantalla) const override {
    Vector2D posicion = getPosicion();
    if (getVidas() == 3) {
        pantalla.at(posicion.getX(), posicion.getY()) = 'N';
    } else {
        pantalla.at(posicion.getX(), posicion.getY()) = 'n';
    }}
};