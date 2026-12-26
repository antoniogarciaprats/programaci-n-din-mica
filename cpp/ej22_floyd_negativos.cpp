// Ejemplo 22. Floyd-Warshall con detección de ciclos negativos.
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>

constexpr int INF = 1'000'000'000;
constexpr int MENOS_INF = std::numeric_limits<int>::min();

struct Arco { int u, v, w; };
using Matriz = std::vector<std::vector<int>>;

Matriz distancias(int n, const std::vector<Arco>& arcos) {
    Matriz d(n, std::vector<int>(n, INF));
    for (int i = 0; i < n; ++i) d[i][i] = 0;
    for (const auto& [u, v, w] : arcos) d[u][v] = w;
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (d[i][k] != INF && d[k][j] != INF && d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];
    return d;
}

int main() {
    const int n = 6;
    const Matriz d = distancias(n, {
        {0, 1, 4}, {1, 2, 1}, {2, 3, -5}, {3, 1, 2}, {3, 4, 6}, {5, 0, 3}, {5, 4, 7}
    });

    // Un valor negativo en la diagonal revela un ciclo negativo.
    std::vector<int> en_ciclo;
    for (int k = 0; k < n; ++k) if (d[k][k] < 0) en_ciclo.push_back(k);
    std::cout << "Nodos en ciclos negativos:";
    for (int k : en_ciclo) std::cout << ' ' << k;
    std::cout << '\n';

    // i -> t -> j con t en un ciclo negativo: la distancia no está acotada.
    Matriz final = d;
    for (int t : en_ciclo)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (d[i][t] != INF && d[t][j] != INF) final[i][j] = MENOS_INF;

    for (const auto& fila : final) {
        for (int x : fila) {
            std::cout << std::setw(6);
            if (x == MENOS_INF) std::cout << "-INF";
            else if (x == INF)  std::cout << "INF";
            else                std::cout << x;
        }
        std::cout << '\n';
    }
}
