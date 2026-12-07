#include <gtest/gtest.h>
#include <sstream>
#include "../src/vector2D.h"

TEST(Vector2DTest, SumaVectores) {
    Vector2D a(30, 19);
    Vector2D b(1, 0);
    Vector2D resultado = a + b;
    EXPECT_EQ(resultado, Vector2D(31, 19));
}

TEST(Vector2DTest, IgualdadVectores) {
    Vector2D a(30, 19);
    Vector2D b(30, 19);
    Vector2D c(1, 0);
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
}

TEST(Vector2DTest, OperadorSalida) {
    Vector2D a(30, 19);
    std::ostringstream salida;
    salida << a;
    EXPECT_FALSE(salida.str().empty());
}
