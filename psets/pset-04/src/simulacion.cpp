#include "juego.h"
#include "coladecomandos.h"
#include "oleadas.h"
#include <iostream>
#include <thread>
#include <atomic>
#include <string>
#include <vector>

int main() {
    auto oleadas = crearOleadas();
    Juego juego(oleadas);
    ColaDeComandos cola;

    std::atomic<int> teclasEnviadas{0};

    
    std::string guion;
    guion += std::string(500, 'r');
    for (int i = 0; i < 500; i++) {
        guion += "ad ";
    }

    std::thread hiloGuion([&]() {
        for (char tecla : guion) {
            cola.agregar(tecla);
            teclasEnviadas++;
        }
    });

    int teclasProcesadas = 0;
    for (int i = 0; i < 3000; i++) {

        while (true) {
            auto tecla = cola.sacar();

            if (!tecla.has_value()) {
                break;
            }

            juego.procesarComando(tecla.value());
            teclasProcesadas++;
        }

        juego.avanzarFotograma();
    }

    hiloGuion.join();
    while (true) {
        auto tecla = cola.sacar();

        if (!tecla.has_value()) {
            break;
        }

        juego.procesarComando(tecla.value());
        teclasProcesadas++;
    }

    std::cout << "Teclas enviadas: "
              << teclasEnviadas.load() << '\n';

    std::cout << "Teclas procesadas: "
              << teclasProcesadas << '\n';

    std::cout << "Partidas terminadas: "
              << juego.cantidadPartidasTerminadas() << '\n';

    std::cout << "Oleada actual: "
              << juego.getOleadaActual() << '\n';

    if (teclasEnviadas.load() == teclasProcesadas) {
        std::cout << "Cuadra\n";
        return 0;
    }
    std::cout << "No cuadra\n";
    return 1;
}
