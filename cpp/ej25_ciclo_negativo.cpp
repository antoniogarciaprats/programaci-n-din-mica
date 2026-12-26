// Ejemplo 25. Extracción de un ciclo negativo con Bellman-Ford.
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Arco { int u, v, w; };

// Nodos de un ciclo negativo (vector vacío si no hay). Empezar con d = 0 equivale
// a añadir un origen ficticio unido a todos los nodos con peso cero.
std::vector<int> ciclo_negativo(const std::vector<Arco>& arcos, int n) {
    std::vector<int> d(n, 0), pred(n, -1);
    int x = -1;
    for (int pasada = 0; pasada < n; ++pasada) {
        x = -1;
        for (const auto& [u, v, w] : arcos)
            if (d[u] + w < d[v]) {
                d[v] = d[u] + w;
                pred[v] = u;
                x = v;
            }
        if (x == -1) return {};                       // estabilizado: no hay ciclo
    }
    for (int i = 0; i < n; ++i) x = pred[x];          // garantiza estar en el ciclo

    std::vector<int> ciclo{x};
    for (int v = pred[x]; v != x; v = pred[v]) ciclo.push_back(v);
    std::reverse(ciclo.begin(), ciclo.end());         // sentido de los arcos
    std::rotate(ciclo.begin(), std::min_element(ciclo.begin(), ciclo.end()), ciclo.end());
    return ciclo;
}

void analizar(const std::string& nombre, const std::vector<Arco>& arcos, int n) {
    auto ciclo = ciclo_negativo(arcos, n);
    if (ciclo.empty()) { std::cout << nombre << ": sin ciclos negativos\n"; return; }

    std::map<std::pair<int, int>, int> peso;
    for (const auto& [u, v, w] : arcos) peso[{u, v}] = w;
    ciclo.push_back(ciclo.front());
    int total = 0;
    std::cout << nombre << ": " << ciclo[0];
    for (std::size_t i = 1; i < ciclo.size(); ++i) {
        total += peso.at({ciclo[i - 1], ciclo[i]});
        std::cout << " -> " << ciclo[i];
    }
    std::cout << "  (peso " << total << ")\n";
}

int main() {
    analizar("Grafo 1", {{0,1,3}, {1,2,4}, {2,3,-6}, {3,4,1}, {4,2,2}, {3,1,1}, {4,5,5}}, 6);
    analizar("Grafo 2", {{0,1,3}, {1,2,4}, {2,3,-6}, {3,4,1}, {4,2,6}, {3,1,3}, {4,5,5}}, 6);
}
