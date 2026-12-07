#pragma once
#include <vector>
#include <string>
#include <stdexcept>
#include <memory>
#include "enemigoraso.h"
#include "enemigozigzag.h"
#include "nodriza.h"
#include "enemigotanque.h"

class Nivel {
    private:
    std::vector<std::string> filas;
    
    public:
    Nivel(const std::vector<std::string>& filas) {
    if (filas.empty() || filas.size() > 18) {
        throw std::invalid_argument("cantidad de filas invalida");
    }
    for (const std::string& fila : filas) {
    if (fila.size() != 60) {
        throw std::invalid_argument("fila de largo distinto a 60");
    }
    }
    for (const std::string& fila : filas) {
    for (char caracter : fila) {
        if (caracter != ' ' && caracter != '#' &&
            caracter != 'W' && caracter != 'M' &&
            caracter != 'N' && caracter != 'T') {
                throw std::invalid_argument("caracter desconocido en el nivel");
            }
    }}
    this->filas = filas;
    }

    Nivel(const Nivel& otro) = delete;
    Nivel& operator=(const Nivel& otro) = delete;
    Nivel(Nivel&& otro) noexcept = default;
    Nivel& operator=(Nivel&& otro) noexcept = default;

    const std::vector<std::string>& getFilas() const {
    return filas;
    }

    static std::unique_ptr<Enemigo> crearEnemigo(
    char caracter, Vector2D posicion) {
    if (caracter == 'W') {
        return std::make_unique<EnemigoRaso>(posicion);
    }
    if (caracter == 'M') {
        return std::make_unique<EnemigoZigzag>(posicion);
    }
    if (caracter == 'N') {
        return std::make_unique<Nodriza>(posicion);
    }
    if (caracter == 'T') {
    return std::make_unique<EnemigoTanque>(posicion);
    }
    throw std::invalid_argument("caracter desconocido en el nivel");
}};