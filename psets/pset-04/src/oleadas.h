
#pragma once
#include <vector>
#include <string>

inline std::vector<std::vector<std::string>> crearOleadas() {
    std::vector<std::vector<std::string>> oleadas;
    std::vector<std::string> oleada1(
        18, std::string(60, ' ')
    );
    for (int x = 10; x <= 40; x += 10) {
        oleada1[2][x] = 'W';
    }
    oleada1[4][20] = 'M';
    oleada1[4][40] = 'M';

    std::vector<std::string> oleada2(
        18, std::string(60, ' ')
    );
    for (int x = 5; x <= 55; x += 10) {
        oleada2[2][x] = 'W';
    }

    oleada2[4][15] = 'M';
    oleada2[4][30] = 'M';
    oleada2[4][45] = 'M';
    oleada2[0][30] = 'N';
    oleada2[6][15] = 'T';
    oleada2[6][45] = 'T';

    std::vector<std::string> oleada3(
        18, std::string(60, ' ')
    );
    for (int x = 5; x <= 54; x += 7) {
        oleada3[2][x] = 'W';
    }
    for (int x = 10; x <= 40; x += 10) {
        oleada3[4][x] = 'M';
    }

    oleada3[0][15] = 'N';
    oleada3[0][45] = 'N';
    oleada3[6][10] = 'T';
    oleada3[6][30] = 'T';
    oleada3[6][50] = 'T';

    oleadas.push_back(oleada1);
    oleadas.push_back(oleada2);
    oleadas.push_back(oleada3);

    for (auto& oleada : oleadas) {
        for (int x = 8; x < 15; x++) {
            oleada[15][x] = '#';
        }

        for (int x = 27; x < 34; x++) {
            oleada[15][x] = '#';
        }

        for (int x = 46; x < 53; x++) {
            oleada[15][x] = '#';
        }
    }

    return oleadas;
}
