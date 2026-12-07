#include <gtest/gtest.h>
#include "../src/coladecomandos.h"
#include <thread>

TEST(ColaDeComandosTest, DosHilosAgreganSinPerderTeclas) {
    ColaDeComandos cola;

    const int cantidad = 1000;

    std::thread hilo1([&]() {
        for (int i = 0; i < cantidad; i++) {
            cola.agregar('a');
        }
    });

    std::thread hilo2([&]() {
        for (int i = 0; i < cantidad; i++) {
            cola.agregar('b');
        }
    });
    hilo1.join();
    hilo2.join();

    int total = 0;
    int cantidadA = 0;
    int cantidadB = 0;

    while (true) {
        auto tecla = cola.sacar();

        if (!tecla.has_value()) {
            break;
        }

        total++;

        if (tecla.value() == 'a') {
            cantidadA++;
        } else if (tecla.value() == 'b') {
            cantidadB++;
        }
    }

    EXPECT_EQ(total, 2000);
    EXPECT_EQ(cantidadA, 1000);
    EXPECT_EQ(cantidadB, 1000);

    EXPECT_FALSE(cola.sacar().has_value());
}
