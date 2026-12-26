// Ejemplo 21. Floyd-Warshall con reconstrucción de caminos.
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

constexpr int INF = 1'000'000'000;
using Matriz = std::vector<std::vector<int>>;

class CaminosMinimos {
public:
    explicit CaminosMinimos(Matriz pesos)
        : d(std::move(pesos)), sig(d.size(), std::vector<int>(d.size(), -1)) {
        const int n = d.size();
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) if (d[i][j] < INF) sig[i][j] = j;
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i) {
                if (d[i][k] == INF) continue;
                for (int j = 0; j < n; ++j)
                    if (d[k][j] != INF && d[i][k] + d[k][j] < d[i][j]) {
                        d[i][j] = d[i][k] + d[k][j];
                        sig[i][j] = sig[i][k];
                    }
            }
    }

    std::vector<int> camino(int i, int j) const {
        std::vector<int> nodos;
        if (sig[i][j] == -1) return nodos;            // j no es alcanzable
        for (nodos.push_back(i); i != j; nodos.push_back(i)) i = sig[i][j];
        return nodos;
    }

    Matriz d;                                         // distancias mínimas
    Matriz sig;                                       // primer nodo tras i
};

void mostrar(const std::string& titulo, const Matriz& a) {
    std::cout << titulo << '\n';
    for (const auto& fila : a) {
        for (int x : fila) {
            std::cout << std::setw(5);
            if (x == INF) std::cout << "INF";
            else          std::cout << x;
        }
        std::cout << '\n';
    }
}

int main() {
    const Matriz pesos = {
        {  0,   6, INF,   2, INF},
        {INF,   0,   3, INF, INF},
        {INF, INF,   0, INF,   4},
        {INF,   3,   9,   0,  12},
        {  5, INF,  -2, INF,   0}
    };
    const CaminosMinimos r(pesos);
    mostrar("Matriz de pesos:", pesos);
    mostrar("Distancias minimas:", r.d);
    mostrar("Siguiente nodo:", r.sig);
    for (auto [i, j] : {std::pair{0, 2}, {3, 0}, {2, 1}}) {
        std::cout << i << " -> " << j << " (coste " << r.d[i][j] << "): ";
        const auto nodos = r.camino(i, j);
        for (std::size_t k = 0; k < nodos.size(); ++k)
            std::cout << (k ? " -> " : "") << nodos[k];
        std::cout << '\n';
    }
}
