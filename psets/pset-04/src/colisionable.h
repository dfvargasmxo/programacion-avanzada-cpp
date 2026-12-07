#pragma once
#include "vector2D.h"

class Colisionable {
    public:
    virtual ~Colisionable() = default;
    virtual Vector2D getPosicion() const = 0;
    virtual void recibirImpacto() = 0;
};