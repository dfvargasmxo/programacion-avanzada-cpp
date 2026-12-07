#include "terminal.h"
#include "coladecomandos.h"
#include "juego.h"
#include <numeric>
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <thread>
#include <atomic>
#include <vector>
#include <string>
#include <functional>
#include <exception>
#include "oleadas.h"

class ModoTerminal {
    public:
    ModoTerminal() {
        activarModoCrudo();
    }
    ~ModoTerminal() {
        restaurarTerminal();
    }
    ModoTerminal(const ModoTerminal&) = delete;
    ModoTerminal& operator=(const ModoTerminal&) = delete;
};

void leerTeclado(
    ColaDeComandos& cola,
    std::atomic<bool>& ejecutando
) {
    while (ejecutando.load()) {
        auto tecla = leerTecla(50);

        if (tecla.has_value()) {
            cola.agregar(tecla.value());
        }
    }
}

void dibujarJuego(const Juego& juego) {
    irAlInicio();

    const Grilla<char>& pantalla = juego.getPantalla();
    std::cout << "========== INVASORES ==========\n";

    std::cout << "Oleada: " << juego.getOleadaActual()
              << " | Vidas: " << juego.getVidas()
              << " | Puntaje: " << juego.getPuntaje()
              << '\n';

    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 60; x++) {
            std::cout << pantalla.at(x, y);
        }
        std::cout << '\n';
    }
    if (juego.estaTerminada()) {
        if (juego.hayVictoria()) {
            std::cout << "\n¡VICTORIA!\n";
        } else {
            std::cout << "\nPARTIDA TERMINADA\n";
        }

        std::cout << "Presiona R para reiniciar o Q para salir.\n";
    }
    std::cout << "\nControles: A/D mover | ESPACIO disparar | R reiniciar | Q salir\n";
    std::cout << "\033[J";
    std::cout.flush();
}

int main() {
    ModoTerminal terminal;
    ColaDeComandos cola;
    std::atomic<bool> ejecutando{true};
    std::thread hiloTeclado;

    try {
        auto oleadas = crearOleadas();
        Juego juego(oleadas);
        std::vector<long long> tiemposFotogramas;
        hiloTeclado = std::thread(
            leerTeclado,
            std::ref(cola),
            std::ref(ejecutando)
        );

        limpiarPantalla();
        while (!juego.debeSalir()) {
            long long inicio = microsegundos();
            while (true) {
                auto tecla = cola.sacar();

                if (!tecla.has_value()) {
                    break;
                }

                juego.procesarComando(tecla.value());

                if (juego.debeSalir()) {
                    break;
                }
            }

            if (juego.debeSalir()) {
                break;
            }
            juego.avanzarFotograma();
            dibujarJuego(juego);
            long long fin = microsegundos();
            tiemposFotogramas.push_back(fin - inicio);
            esperarMilisegundos(50);
        }

        ejecutando.store(false);
        hiloTeclado.join();
        std::cout << "\n===== RENDIMIENTO =====\n";
        std::cout << "Total de fotogramas: " << tiemposFotogramas.size() << '\n';
        if (!tiemposFotogramas.empty()) {
            
        long long total = std::accumulate(
        tiemposFotogramas.begin(),
        tiemposFotogramas.end(),
        0LL);
        
        double promedio =
        static_cast<double>(total) /
        tiemposFotogramas.size();
        
        long long peor = *std::max_element(
        tiemposFotogramas.begin(),
        tiemposFotogramas.end()
    );
    
    auto lentos = std::count_if(
        tiemposFotogramas.begin(),
        tiemposFotogramas.end(),
        [](long long tiempo) {
            return tiempo > 16700;
        }
    );

    std::cout << std::fixed << std::setprecision(3);

    std::cout << "Tiempo promedio: "
              << promedio / 1000.0 << " ms\n";

    std::cout << "Peor fotograma: "
              << peor / 1000.0 << " ms\n";

    std::cout << "Fotogramas mayores a 16.7 ms: "
              << lentos << '\n';
}

        std::cout << "\n========== RESULTADOS ==========\n";
        std::cout << "Puntaje final: " << juego.getPuntaje() << '\n';

        std::cout << "Partidas terminadas: "
                  << juego.cantidadPartidasTerminadas() << '\n';

        auto mejor = juego.mejorPuntaje();

        if (mejor.has_value()) {
            std::cout << "Mejor puntaje: " << mejor.value() << '\n';
        } else {
            std::cout << "Mejor puntaje: ninguna partida terminada\n";
        }

    } catch (const std::exception& e) {
        ejecutando.store(false);

        if (hiloTeclado.joinable()) {
            hiloTeclado.join();
        }

        std::cerr << "\nError: " << e.what() << '\n';
        return 1;

    } catch (...) {
        ejecutando.store(false);

        if (hiloTeclado.joinable()) {
            hiloTeclado.join();
        }

        std::cerr << "\nError desconocido.\n";
        return 1;
    }

    return 0;
}

