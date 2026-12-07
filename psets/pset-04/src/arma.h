#pragma once
#include <stdexcept>
#include <optional>

class Arma {
    private:
    int cadencia;
    std::optional<int> ultimoDisparo;

    public:
    Arma(int cadencia = 5) {
    if (cadencia < 1) {
        throw std::invalid_argument("Cadencia invalida");
    }
    this->cadencia = cadencia;
    this->ultimoDisparo = std::nullopt;
    }

    int getCadencia() const {
    return cadencia;
    }

    void setCadencia(int cadencia) {
    if (cadencia < 1) {
        throw std::invalid_argument("Cadencia invalida");
    }
    this->cadencia = cadencia;
    }

    bool puedeDisparar(int fotogramaActual) const {
    if (!ultimoDisparo.has_value()) {
        return true;
    }
    return fotogramaActual - ultimoDisparo.value() >= cadencia;
    }

    void registrarDisparo(int fotogramaActual) {
    ultimoDisparo = fotogramaActual;    
    }
};