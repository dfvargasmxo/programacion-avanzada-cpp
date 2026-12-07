#pragma once
#include "enemigo.h"

class EnemigoTanque : public Enemigo {
    private:
    int direccion;
    int columnaInicial;
    public:
    EnemigoTanque(Vector2D posicion)
        : Enemigo(posicion, 2, 'T') {
        direccion = 1;
        columnaInicial = posicion.getX();
    }
    void mover(int fotogramaActual) override {
        if (fotogramaActual % 12 != 0) {
            return;
        }

        Vector2D posicion = getPosicion();
        Vector2D nuevaPosicion =
            posicion + Vector2D(direccion, 0);

        if (nuevaPosicion.getX() < 0 ||
            nuevaPosicion.getX() >= 60) {

            direccion = -direccion;

            setPosicion(
                posicion + Vector2D(0, 1)
            );
        }else 
        {setPosicion(nuevaPosicion);
        }
    }

    bool puedeDisparar(int fotogramaActual) const override {
        return (fotogramaActual + columnaInicial) % 75 == 0;
    }
    int getPuntos() const override {
        return 50;
    }
};
