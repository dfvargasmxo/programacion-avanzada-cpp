#include <gtest/gtest.h>
#include "../src/juego.h"
#include <vector>
#include <string>

std::vector<std::string> crearFilas(
    char enemigo, int x, int y
) {
    std::vector<std::string> filas(
        18, std::string(60, ' ')
    );

    filas[y][x] = enemigo;

    return filas;
}

TEST(JuegoTest, DestruirEnemigoYSumarPuntos) {
    std::vector<std::vector<std::string>> oleadas = {
        crearFilas('W', 30, 17)
    };

    Juego juego(oleadas);

    juego.procesarComando(' ');
    juego.avanzarFotograma();

    EXPECT_EQ(juego.getPuntaje(), 10);
    EXPECT_EQ(juego.cantidadEnemigos(), 0);
    EXPECT_TRUE(juego.estaTerminada());
    EXPECT_TRUE(juego.hayVictoria());
}

TEST(JuegoTest, ProyectilEnemigoQuitaUnaVida) {
    std::vector<std::vector<std::string>> oleadas = {
        crearFilas('N', 25, 17)
    };

    Juego juego(oleadas);

    for (int i = 0; i < 16; i++) {
        juego.avanzarFotograma();
    }

    EXPECT_EQ(juego.getVidas(), 2);
    EXPECT_FALSE(juego.estaTerminada());
}

TEST(JuegoTest, PasarALaSiguienteOleada) {
    std::vector<std::vector<std::string>> oleadas = {
        crearFilas('W', 30, 17),
        crearFilas('M', 10, 0)
    };

    Juego juego(oleadas);

    EXPECT_EQ(juego.getOleadaActual(), 1);

    juego.procesarComando(' ');
    juego.avanzarFotograma();

    EXPECT_EQ(juego.getOleadaActual(), 2);
    EXPECT_EQ(juego.cantidadEnemigos(), 1);
    EXPECT_FALSE(juego.estaTerminada());
}

TEST(JuegoTest, EnemigoLlegaALaFila19) {
    std::vector<std::vector<std::string>> oleadas = {
        crearFilas('W', 59, 17)
    };

    Juego juego(oleadas);
    juego.procesarComando('d');

    for (int i = 0; i < 610; i++) {
        juego.avanzarFotograma();

        if (juego.estaTerminada()) {
            break;
        }
    }

    EXPECT_TRUE(juego.estaTerminada());
    EXPECT_FALSE(juego.hayVictoria());
    EXPECT_EQ(juego.getVidas(), 0);
}
