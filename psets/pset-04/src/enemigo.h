#pragma once
#include "entidad.h"

class Enemigo : public Entidad {
    private:
    char simbolo;
    
    public:
    Enemigo(Vector2D posicion, int vidas, char simbolo)
    : Entidad(posicion, vidas) {
    this->simbolo = simbolo;
    }

    virtual ~Enemigo() = default;
    virtual void mover(int fotogramaActual) = 0;
    virtual bool puedeDisparar(int fotogramaActual) const = 0;
    virtual int getPuntos() const = 0;

    void dibujar(Grilla<char>& pantalla) const override {
    Vector2D posicion = getPosicion();
    pantalla.at(posicion.getX(), posicion.getY()) = simbolo;
    }
};