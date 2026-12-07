#pragma once
#include <vector>
#include <optional>
#include <stdexcept>
#include <algorithm>

class Marcador {
    private:
    int puntajeActual;
    std::vector<int> puntajesTerminados;
    
    public:
    Marcador() {
    puntajeActual = 0;
    }

    void sumarPuntos(int puntos) {
    if (puntos < 0) {
        throw std::invalid_argument("Puntos negativos");
    }
    puntajeActual += puntos;
    }

    int getPuntajeActual() const {
    return puntajeActual;
    }

    void registrarPartidaTerminada() {
    puntajesTerminados.push_back(puntajeActual);
    }

    void reiniciarPuntaje() {
    puntajeActual = 0;
    }

    std::optional<int> mejorPuntaje() const {
    if (puntajesTerminados.empty()) {
        return std::nullopt;
    }

    return *std::max_element(
        puntajesTerminados.begin(),
        puntajesTerminados.end()
    );
    }

    int cantidadPartidasTerminadas() const {
    return static_cast<int>(puntajesTerminados.size());
    }
};