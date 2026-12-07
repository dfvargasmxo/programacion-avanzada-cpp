#pragma once
#include "grilla.h"

class Dibujable {
    public:
    virtual ~Dibujable() = default;
    virtual void dibujar(Grilla<char>& pantalla) const = 0;
};