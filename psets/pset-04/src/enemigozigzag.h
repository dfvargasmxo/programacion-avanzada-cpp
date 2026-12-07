#pragma once
#include "enemigo.h"

class EnemigoZigzag : public Enemigo {
    private:
    int direccion;
    int avances;
    
    public:
    EnemigoZigzag(Vector2D posicion)
    : Enemigo(posicion, 1, 'M') {
    direccion = 1;
    avances = 0;
    }

    void mover(int fotogramaActual) override {
    if (fotogramaActual % 5 != 0) {
        return;
    }

    Vector2D posicion = getPosicion();
    Vector2D nuevaPosicion = posicion + Vector2D(direccion, 0);
    if (nuevaPosicion.getX() < 0 || nuevaPosicion.getX() >= 60) {
    direccion = -direccion;
    avances = 0;
    return;
    }
    setPosicion(nuevaPosicion);
    avances++;
    if (avances == 4) {
    direccion = -direccion;
    setPosicion(getPosicion() + Vector2D(0, 1));
    avances = 0;}}

    bool puedeDisparar(int) const override {
    return false;
    }

    int getPuntos() const override {
    return 20;
    }
};