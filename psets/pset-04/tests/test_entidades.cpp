#include <gtest/gtest.h>
#include "../src/arma.h"
#include "../src/enemigoraso.h"
#include "../src/enemigozigzag.h"
#include "../src/nodriza.h"

TEST(ArmaTest, CadenciaDeDisparo) {
    Arma arma(5);

    EXPECT_TRUE(arma.puedeDisparar(0));

    arma.registrarDisparo(0);

    EXPECT_FALSE(arma.puedeDisparar(1));
    EXPECT_FALSE(arma.puedeDisparar(4));
    EXPECT_TRUE(arma.puedeDisparar(5));
}

TEST(ArmaTest, CadenciaInvalida) {
    EXPECT_THROW(Arma arma(0), std::invalid_argument);
}

TEST(EnemigoRasoTest, MovimientoNormal) {
    EnemigoRaso enemigo(Vector2D(10, 5));

    enemigo.mover(9);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(10, 5));

    enemigo.mover(10);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(11, 5));
}

TEST(EnemigoRasoTest, MovimientoEnElBorde) {
    EnemigoRaso enemigo(Vector2D(59, 5));

    enemigo.mover(10);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(59, 6));

    enemigo.mover(20);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(58, 6));
}

TEST(EnemigoZigzagTest, MovimientoZigzag) {
    EnemigoZigzag enemigo(Vector2D(10, 5));

    enemigo.mover(5);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(11, 5));

    enemigo.mover(10);
    enemigo.mover(15);
    enemigo.mover(20);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(14, 6));

    enemigo.mover(25);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(13, 6));
}

TEST(EnemigoZigzagTest, MovimientoEnElBorde) {
    EnemigoZigzag enemigo(Vector2D(59, 5));

    enemigo.mover(5);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(59, 5));

    enemigo.mover(10);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(58, 5));
}

TEST(NodrizaTest, MovimientoNormal) {
    Nodriza enemigo(Vector2D(10, 5));

    enemigo.mover(2);
    EXPECT_EQ(enemigo.getPosicion(), Vector2D(10, 5));

    enemigo.mover(3);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(11, 5));
}

TEST(NodrizaTest, MovimientoEnElBorde) {
    Nodriza enemigo(Vector2D(59, 5));

    enemigo.mover(3);

    EXPECT_EQ(enemigo.getPosicion(), Vector2D(58, 5));
}
