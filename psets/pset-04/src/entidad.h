#pragma once
#include <stdexcept>
#include "dibujable.h"
#include "colisionable.h"

class Entidad : public Dibujable, public Colisionable {
    private:
    Vector2D posicion;
    int vidas;
    
    public:
    Entidad(Vector2D posicion, int vidas) {
    if (vidas < 0) {
        throw std::invalid_argument("Vidas invalidas");
    }
    this->posicion = posicion;
    this->vidas = vidas;
    }

    virtual ~Entidad() = default;
    Vector2D getPosicion() const override {
    return posicion;
    }

    void recibirImpacto() override {
    if (vidas > 0) {
        vidas--;
    }}

    int getVidas() const {
    return vidas;
    }

    void setPosicion(Vector2D posicion) {
    this->posicion = posicion;
    }

    bool estaDestruida() const {
    return vidas <= 0;
    }

    virtual void dibujar(Grilla<char>& pantalla) const override = 0;
};