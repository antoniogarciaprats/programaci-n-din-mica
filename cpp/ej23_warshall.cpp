// Ejemplo 23. Cierre transitivo: Warshall clásico y con filas de bits.
#include <bitset>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

constexpr int N = 6;
using Filas = std::vector<std::bitset<N>>;

void warshall(std::vector<std::vector<bool>>& r) {
    const std::size_t n = r.size();
    for (std::size_t k = 0; k < n; ++k)
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j)
                if (r[i][k] && r[k][j]) r[i][j] = true;
}

// Cada fila es un conjunto de bits: la unión se hace por palabras completas.
void warshall_bits(Filas& fila) {
    for (std::size_t k = 0; k < fila.size(); ++k)
        for (auto& f : fila)
            if (f.test(k)) f |= fila[k];
}

int main() {
    const std::vector<std::string> modulo = {"app", "web", "api", "datos", "log", "pruebas"};
    // {a, b}: el módulo a depende de b
    const std::vector<std::pair<int, int>> arcos = {
        {0, 1}, {0, 2}, {1, 2}, {2, 3}, {3, 4}, {5, 0}
    };
    std::vector<std::vector<bool>> r(N, std::vector<bool>(N, false));
    Filas fila(N);
    for (auto [a, b] : arcos) {
        r[a][b] = true;
        fila[a].set(b);
    }
    warshall(r);
    warshall_bits(fila);

    bool iguales = true;
    for (int i = 0; i < N; ++i) {
        std::cout << std::left << std::setw(8) << modulo[i] << std::right;
        for (int j = 0; j < N; ++j) {
            std::cout << ' ' << r[i][j];
            iguales = iguales && r[i][j] == fila[i].test(j);
        }
        std::cout << "   depende de:";
        for (int j = 0; j < N; ++j) if (r[i][j]) std::cout << ' ' << modulo[j];
        std::cout << '\n';
    }
    std::cout << "Las dos versiones coinciden: " << (iguales ? "si" : "no") << '\n';
}
