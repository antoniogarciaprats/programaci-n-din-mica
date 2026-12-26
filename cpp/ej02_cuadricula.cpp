// Ejemplo 2. Camino de coste mínimo en una cuadrícula (derecha o abajo).
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using Matriz = std::vector<std::vector<int>>;

const Matriz coste = {
    {3, 1, 4, 2, 8},
    {2, 9, 1, 3, 1},
    {5, 2, 7, 1, 6},
    {4, 3, 2, 5, 1}
};

// Descendente: mínimo coste de (0,0) a (i,j). memo = 0 señala lo pendiente.
int minimo_memo(int i, int j, Matriz& memo) {
    if (i == 0 && j == 0) return coste[0][0];
    int& celda = memo[i][j];
    if (celda != 0) return celda;
    int mejor;
    if (i == 0)      mejor = minimo_memo(0, j - 1, memo);
    else if (j == 0) mejor = minimo_memo(i - 1, 0, memo);
    else             mejor = std::min(minimo_memo(i - 1, j, memo),
                                      minimo_memo(i, j - 1, memo));
    return celda = mejor + coste[i][j];
}

// Ascendente: devuelve los costes y las decisiones ('A' arriba, 'I' izquierda).
std::pair<Matriz, std::vector<std::string>> minimo_tabla() {
    const int f = coste.size(), c = coste[0].size();
    Matriz d = coste;
    std::vector<std::string> dir(f, std::string(c, '*'));
    for (int i = 0; i < f; ++i)
        for (int j = 0; j < c; ++j) {
            if (i == 0 && j == 0) continue;
            if (j == 0 || (i > 0 && d[i - 1][j] <= d[i][j - 1])) {
                d[i][j] += d[i - 1][j];
                dir[i][j] = 'A';
            } else {
                d[i][j] += d[i][j - 1];
                dir[i][j] = 'I';
            }
        }
    return {d, dir};
}

int main() {
    const int f = coste.size(), c = coste[0].size();
    Matriz memo(f, std::vector<int>(c, 0));
    const auto [d, dir] = minimo_tabla();

    std::cout << "Tabla de costes acumulados:\n";
    for (const auto& fila : d) {
        for (int v : fila) std::cout << std::setw(4) << v;
        std::cout << '\n';
    }
    std::cout << "Coste (descendente): " << minimo_memo(f - 1, c - 1, memo) << '\n';
    std::cout << "Coste (ascendente) : " << d[f - 1][c - 1] << '\n';

    std::vector<std::pair<int, int>> camino{{f - 1, c - 1}};
    while (dir[camino.back().first][camino.back().second] != '*') {
        auto [i, j] = camino.back();
        if (dir[i][j] == 'A') camino.emplace_back(i - 1, j);
        else                  camino.emplace_back(i, j - 1);
    }
    std::reverse(camino.begin(), camino.end());
    std::cout << "Camino:";
    for (auto [i, j] : camino) std::cout << " (" << i << ',' << j << ')';
    std::cout << '\n';
}
