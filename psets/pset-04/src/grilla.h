#pragma once
#include <stdexcept>
#include <utility>

template <typename T>
class Grilla {
private:
    int ancho;
    int alto;
    T* datos;
    
    public:
    Grilla(int ancho, int alto) {
    if (ancho <= 0 || alto <= 0) {
        throw std::invalid_argument("Dimensiones invalidas");
    }

    this->ancho = ancho;
    this->alto = alto;
    datos = new T[ancho * alto]{};
   }

   ~Grilla() {
        delete[] datos;
    }

    Grilla(const Grilla& otra) = delete;
    Grilla& operator=(const Grilla& otra) = delete;

    Grilla(Grilla&& otra) noexcept {
    ancho = otra.ancho;
    alto = otra.alto;
    datos = otra.datos;
    otra.ancho = 0;
    otra.alto = 0;
    otra.datos = nullptr;
    }

    Grilla& operator=(Grilla&& otra) noexcept {
    if (this != &otra) {
        delete[] datos;
        ancho = otra.ancho;
        alto = otra.alto;
        datos = otra.datos;
        otra.ancho = 0;
        otra.alto = 0;
        otra.datos = nullptr;
    }
    return *this;   
    }

    T& at(int x, int y) {
    if (x < 0 || x >= ancho || y < 0 || y >= alto) {
        throw std::out_of_range("Posicion fuera de la grilla");
    }
    return datos[y * ancho + x];
    }

    const T& at(int x, int y) const {
    if (x < 0 || x >= ancho || y < 0 || y >= alto) {
        throw std::out_of_range("Posicion fuera de la grilla");
    }
    return datos[y * ancho + x];
    }
    int getAncho() const {
    return ancho;
    }
    int getAlto() const {
    return alto;
    }
};