#pragma once
#include <vector>
#include <memory>
#include <map>
#include <optional>
#include <algorithm>
#include <string>
#include <stdexcept>
#include "nivel.h"
#include "marcador.h"
#include "navejugador.h"
#include "proyectil.h"
#include "enemigo.h"
#include "grilla.h"
#include <cstddef>

class Juego {
    private:
    std::vector<Nivel> niveles;
    std::vector<std::unique_ptr<Enemigo>> enemigos;
    std::vector<std::unique_ptr<Proyectil>> proyectiles;
    NaveJugador nave;
    Marcador marcador;
    Grilla<char> pantalla;
    Grilla<int> bunkeres;
    int oleadaActual;
    int fotogramaActual;
    bool partidaTerminada;
    bool victoria;
    bool salirSolicitado;

    enum class Comando {
    Izquierda,
    Derecha,
    Disparar,
    Reiniciar,
    Salir};

    void cargarOleada() {
    enemigos.clear();
    proyectiles.clear();
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 60; x++) {
            bunkeres.at(x, y) = 0;
        }
    }
    const auto& filas = niveles[oleadaActual].getFilas();
    for (int y = 0; y < static_cast<int>(filas.size()); y++) {
        for (int x = 0; x < 60; x++) {
            char caracter = filas[y][x];
            if (caracter == '#') {
                bunkeres.at(x, y) = 3;
            } else if (caracter != ' ') {
                enemigos.push_back(
                    Nivel::crearEnemigo(caracter, Vector2D(x, y))
                );
            }
        }}}
    void reiniciarPartida() {
    nave = NaveJugador();
    marcador.reiniciarPuntaje();
    oleadaActual = 0;
    fotogramaActual = 0;
    partidaTerminada = false;
    victoria = false;
    cargarOleada();
    dibujarCampo();} 

    void dispararJugador() {
    if (!nave.puedeDisparar(fotogramaActual)) {
        return;
    }
    Vector2D posicion = nave.getPosicion() + Vector2D(0, -1);
    proyectiles.push_back(
        std::make_unique<Proyectil>(posicion, true)
    );
    nave.registrarDisparo(fotogramaActual);
    }

    void moverProyectiles() {
    for (auto& proyectil : proyectiles) {
        proyectil->mover();
    }
    }

    void moverEnemigos() {
    for (auto& enemigo : enemigos) {
        enemigo->mover(fotogramaActual);
    if (enemigo->puedeDisparar(fotogramaActual)) {
            Vector2D posicion = enemigo->getPosicion() + Vector2D(0, 1);

            proyectiles.push_back(
                std::make_unique<Proyectil>(posicion, false)
            );}}
    }

    std::optional<std::size_t> buscarEnemigo(Vector2D posicion) const {
    auto it = std::find_if(
        enemigos.begin(),
        enemigos.end(),
        [&posicion](const auto& enemigo) {
            return !enemigo->estaDestruida() &&
                   enemigo->getPosicion() == posicion;
        }
    );
    if (it == enemigos.end()) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(it - enemigos.begin());
    }
    
    void gestionarColisiones() {
    for (auto& proyectil : proyectiles) {
        if (proyectil->fueraDelCampo()) {
            proyectil->recibirImpacto();
            continue;
        }
        Vector2D posicion = proyectil->getPosicion();
        int& resistencia = bunkeres.at(
            posicion.getX(),
            posicion.getY()
        );
        if (resistencia > 0) {
            resistencia--;
            proyectil->recibirImpacto();
            continue;
        }
        if (proyectil->getDelJugador()) {
            auto indice = buscarEnemigo(posicion);
            
            if (indice.has_value()) {
                auto& enemigo = enemigos[indice.value()];

        enemigo->recibirImpacto();
        proyectil->recibirImpacto();
        if (enemigo->estaDestruida()) {
            marcador.sumarPuntos(enemigo->getPuntos());
        }}
    } else {
        if (nave.getPosicion() == posicion) {
            nave.recibirImpacto();
            proyectil->recibirImpacto();
            }}}
    for (auto& enemigo : enemigos) {
    if (enemigo->estaDestruida()) {
        continue;
    }
    Vector2D posicion = enemigo->getPosicion();
    bunkeres.at(posicion.getX(), posicion.getY()) = 0;
    if (posicion.getY() == 19) {
        while (!nave.estaDestruida()) {
            nave.recibirImpacto();}}
        }
    }

    void eliminarDestruidos() {
    std::erase_if(proyectiles, [](const auto& proyectil) {
        return proyectil->estaDestruida();
    });
    std::erase_if(enemigos, [](const auto& enemigo) {
        return enemigo->estaDestruida();
    });
    }

    void comprobarEstadoPartida() {
    if (nave.estaDestruida()) {
        partidaTerminada = true;
        victoria = false;
        marcador.registrarPartidaTerminada();
        return;
    }

    if (enemigos.empty()) {
        if (oleadaActual + 1 < static_cast<int>(niveles.size())) {
            oleadaActual++;
            cargarOleada();
        } else {
            partidaTerminada = true;
            victoria = true;
            marcador.registrarPartidaTerminada();
        }}
    }
    
    void dibujarCampo() {
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 60; x++) {
            pantalla.at(x, y) = ' ';
        }}
    for (int y = 0; y < 20; y++) {
    for (int x = 0; x < 60; x++) {
        int resistencia = bunkeres.at(x, y);

        if (resistencia == 3) {
            pantalla.at(x, y) = '#';
        } else if (resistencia == 2) {
            pantalla.at(x, y) = '+';
        } else if (resistencia == 1) {
            pantalla.at(x, y) = '.';
        }}}

        for (const auto& enemigo : enemigos) {
            enemigo->dibujar(pantalla);
        }
        for (const auto& proyectil : proyectiles) {
            proyectil->dibujar(pantalla);
        }
        if (!nave.estaDestruida()) {
            nave.dibujar(pantalla);
        }
    }

    const std::map<char, Comando> comandos = {
    {'a', Comando::Izquierda},
    {'A', Comando::Izquierda},
    {'d', Comando::Derecha},
    {'D', Comando::Derecha},
    {' ', Comando::Disparar},
    {'r', Comando::Reiniciar},
    {'R', Comando::Reiniciar},
    {'q', Comando::Salir},
    {'Q', Comando::Salir}};

    public:
    Juego(const std::vector<std::vector<std::string>>& oleadas)
    : pantalla(60, 20), bunkeres(60, 20) {
        oleadaActual = 0;
        fotogramaActual = 0;
        partidaTerminada = false;
        victoria = false;
        salirSolicitado = false;
        if (oleadas.empty()) {
            throw std::invalid_argument("No hay oleadas");
        }
        for (const auto& filas : oleadas) {
            niveles.emplace_back(filas);
        }
        cargarOleada();
        dibujarCampo(); 
    }

    void procesarComando(char tecla) {
    auto it = comandos.find(tecla);
    if (it == comandos.end()) {
        return;
    }
    Comando comando = it->second;
    if (comando == Comando::Salir) {
        salirSolicitado = true;
        return;
    }
    if (partidaTerminada) {
        if (comando == Comando::Reiniciar) {
            reiniciarPartida();
        }
        return;
    }
    switch (comando) {
        case Comando::Izquierda:
            nave.mover(-1);
            break;
        case Comando::Derecha:
            nave.mover(1);
            break;
        case Comando::Disparar:
        dispararJugador();
        break;
        case Comando::Reiniciar:
        case Comando::Salir:
        break;
        }
    }

    void avanzarFotograma() {
    if (partidaTerminada || salirSolicitado) {
        return;
    }
    fotogramaActual++;
    moverProyectiles();
    moverEnemigos();
    gestionarColisiones();
    eliminarDestruidos();
    comprobarEstadoPartida();
    dibujarCampo();}

    const Grilla<char>& getPantalla() const {
    return pantalla;
    }
    
    int getOleadaActual() const {
    return oleadaActual + 1;
    }

    int getFotogramaActual() const {
    return fotogramaActual;
    }

    int getVidas() const {
    return nave.getVidas();
    }

    int getPuntaje() const {
    return marcador.getPuntajeActual();
    }

    bool estaTerminada() const {
    return partidaTerminada;
    }

    bool hayVictoria() const {
    return victoria;
    }

    bool debeSalir() const {
    return salirSolicitado;
    }

    std::optional<int> mejorPuntaje() const {
    return marcador.mejorPuntaje();
    }

    int cantidadPartidasTerminadas() const {
    return marcador.cantidadPartidasTerminadas();
    }

    int cantidadEnemigos() const {
    return static_cast<int>(enemigos.size());
    }
    
    int cantidadProyectiles() const {
    return static_cast<int>(proyectiles.size());
    }

    Vector2D getPosicionNave() const {
    return nave.getPosicion();
    }
};