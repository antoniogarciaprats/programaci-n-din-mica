// Ejemplo 24. Bellman-Ford con parada anticipada y reconstrucción de caminos.
#include <iomanip>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

constexpr int INF = 1'000'000'000;

struct Arco { int u, v, w; };
struct Resultado { std::vector<int> d, pred; };

// Resultado vacío si hay un ciclo negativo alcanzable desde el origen.
std::optional<Resultado> bellman_ford(int n, const std::vector<Arco>& arcos, int origen) {
    Resultado r{std::vector<int>(n, INF), std::vector<int>(n, -1)};
    r.d[origen] = 0;
    for (int pasada = 1; pasada <= n; ++pasada) {
        bool cambio = false;
        for (const auto& [u, v, w] : arcos)
            if (r.d[u] != INF && r.d[u] + w < r.d[v]) {
                r.d[v] = r.d[u] + w;
                r.pred[v] = u;
                cambio = true;
            }
        std::cout << "Pasada " << pasada << ':';
        if (!cambio) { std::cout << " sin cambios, fin\n"; return r; }
        for (int x : r.d)
            std::cout << std::setw(5) << (x == INF ? "INF" : std::to_string(x));
        std::cout << '\n';
    }
    return std::nullopt;                     // la pasada n aún mejoró algo
}

std::string camino(const std::vector<int>& pred, int v) {
    if (pred[v] == -1) return std::to_string(v);
    return camino(pred, pred[v]) + " -> " + std::to_string(v);
}

int main() {
    const int n = 6;
    const std::vector<Arco> arcos = {
        {4, 5, 2}, {3, 4, 1}, {1, 3, 3}, {2, 1, -4}, {0, 1, 7},
        {0, 2, 6}, {2, 4, 9}, {1, 4, 5}, {3, 5, 8}
    };
    const auto r = bellman_ford(n, arcos, 0);
    if (!r) {
        std::cout << "Existe un ciclo negativo alcanzable\n";
        return 1;
    }
    for (int v = 0; v < n; ++v)
        std::cout << "Hasta " << v << ": coste " << std::setw(3) << r->d[v]
                  << ", camino " << camino(r->pred, v) << '\n';
}
