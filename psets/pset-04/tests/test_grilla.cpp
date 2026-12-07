#include <gtest/gtest.h>
#include "../src/grilla.h"
#include <stdexcept>
#include <utility>

TEST(GrillaTest, LecturaYEscritura) {
    Grilla<int> grilla(4, 3);

    grilla.at(2, 1) = 50;

    EXPECT_EQ(grilla.at(2, 1), 50);
}
TEST(GrillaTest, FueraDeRango) {
    Grilla<int> grilla(4, 3);

    EXPECT_THROW(grilla.at(5, 1), std::out_of_range);
}
TEST(GrillaTest, DimensionesInvalidas) {
    EXPECT_THROW(Grilla<int>(0, 3), std::invalid_argument);
    EXPECT_THROW(Grilla<int>(4, 0), std::invalid_argument);
}
TEST(GrillaTest, ConstructorMovimiento) {
    Grilla<int> original(4, 3);
    original.at(2, 1) = 50;
    Grilla<int> nueva = std::move(original);
    EXPECT_EQ(nueva.at(2, 1), 50);
    EXPECT_EQ(original.getAncho(), 0);
    EXPECT_EQ(original.getAlto(), 0);
}
TEST(GrillaTest, AsignacionMovimiento) {
    Grilla<int> original(4, 3);
    original.at(2, 1) = 50;
    Grilla<int> destino(2, 2);
    destino = std::move(original);
    EXPECT_EQ(destino.at(2, 1), 50);
    EXPECT_EQ(original.getAncho(), 0);
    EXPECT_EQ(original.getAlto(), 0);
}
