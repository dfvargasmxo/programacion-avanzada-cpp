#include <gtest/gtest.h>
#include "../src/nivel.h"
#include <vector>
#include <string>
#include <stdexcept>

TEST(NivelTest, CantidadDeFilasInvalida) {
    std::vector<std::string> filasVacias;

    EXPECT_THROW(Nivel{filasVacias}, std::invalid_argument);

    std::vector<std::string> demasiadasFilas(
        19, std::string(60, ' ')
    );

    EXPECT_THROW(Nivel{demasiadasFilas}, std::invalid_argument);
}

TEST(NivelTest, LongitudDeFilaInvalida) {
    std::vector<std::string> filas = {
        std::string(59, ' ')
    };

    EXPECT_THROW(Nivel{filas}, std::invalid_argument);
}

TEST(NivelTest, CaracterDesconocido) {
    std::vector<std::string> filas = {
        std::string(60, ' ')
    };

    filas[0][0] = 'X';

    EXPECT_THROW(Nivel{filas}, std::invalid_argument);
}

TEST(NivelTest, NivelValido) {
    std::vector<std::string> filas = {
        std::string(60, ' ')
    };

    filas[0][0] = 'W';
    filas[0][1] = 'M';
    filas[0][2] = 'N';
    filas[0][3] = '#';

    EXPECT_NO_THROW(Nivel{filas});
}

