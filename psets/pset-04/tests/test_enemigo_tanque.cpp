#include <gtest/gtest.h>
#include "../src/enemigotanque.h"
#include "../src/nivel.h"

TEST(EnemigoTanqueTest, VidasYPuntaje) {
    EnemigoTanque tanque(Vector2D(10, 5));

    EXPECT_EQ(tanque.getVidas(), 2);
    EXPECT_EQ(tanque.getPuntos(), 50);
}

TEST(EnemigoTanqueTest, MovimientoNormal) {
    EnemigoTanque tanque(Vector2D(10, 5));

    tanque.mover(12);

    EXPECT_EQ(tanque.getPosicion(), Vector2D(11, 5));
}

TEST(EnemigoTanqueTest, MovimientoEnElBorde) {
    EnemigoTanque tanque(Vector2D(59, 5));

    tanque.mover(12);

    EXPECT_EQ(tanque.getPosicion(), Vector2D(59, 6));

    tanque.mover(24);

    EXPECT_EQ(tanque.getPosicion(), Vector2D(58, 6));
}

TEST(EnemigoTanqueTest, CadenciaDeDisparo) {
    EnemigoTanque tanque(Vector2D(10, 5));

    EXPECT_FALSE(tanque.puedeDisparar(1));
    EXPECT_TRUE(tanque.puedeDisparar(65));
}

TEST(EnemigoTanqueTest, FabricaReconoceTanque) {
    auto enemigo = Nivel::crearEnemigo(
        'T', Vector2D(10, 5)
    );

    ASSERT_NE(enemigo, nullptr);

    EXPECT_EQ(enemigo->getVidas(), 2);
    EXPECT_EQ(enemigo->getPuntos(), 50);
}

TEST(EnemigoTanqueTest, NivelAceptaTanque) {
    std::vector<std::string> filas(18, std::string(60, ' '));

    filas[2][10] = 'T';

    EXPECT_NO_THROW(Nivel{filas});
}