// Ejemplo 20. Programación dinámica sobre un grafo acíclico: planificación.
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

struct Tarea { std::string nombre; int dias; };

int main() {
    const std::vector<Tarea> tarea = {
        {"Analisis", 4}, {"Base datos", 3}, {"Interfaz", 6}, {"Servicio", 5},
        {"Pruebas", 4}, {"Manual", 2}, {"Entrega", 1}
    };
    const int n = tarea.size();
    std::vector<std::vector<int>> sucesoras(n);       // listas de adyacencia
    std::vector<int> grado(n, 0), inicio(n, 0), previa(n, -1), orden;
    for (auto [u, v] : std::vector<std::pair<int, int>>{
             {0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}, {2, 5}, {4, 6}, {5, 6}, {0, 5}}) {
        sucesoras[u].push_back(v);                    // u termina antes de v
        ++grado[v];
    }

    std::queue<int> lista;                            // tareas sin pendientes (Kahn)
    for (int u = 0; u < n; ++u) if (grado[u] == 0) lista.push(u);
    while (!lista.empty()) {
        const int u = lista.front();
        lista.pop();
        orden.push_back(u);
        for (int v : sucesoras[u]) {
            if (int fin = inicio[u] + tarea[u].dias; fin > inicio[v]) {
                inicio[v] = fin;                      // camino más largo hasta v
                previa[v] = u;
            }
            if (--grado[v] == 0) lista.push(v);
        }
    }
    if (static_cast<int>(orden.size()) < n) {
        std::cerr << "El grafo contiene un ciclo\n";
        return 1;
    }

    auto fin = [&](int u) { return inicio[u] + tarea[u].dias; };
    for (int u : orden)
        std::cout << std::left << std::setw(10) << tarea[u].nombre << std::right
                  << " inicio " << std::setw(2) << inicio[u]
                  << ", fin " << std::setw(2) << fin(u) << '\n';

    const int ultima = *std::max_element(orden.begin(), orden.end(),
                                         [&](int a, int b) { return fin(a) < fin(b); });
    std::string ruta = tarea[ultima].nombre;
    for (int u = previa[ultima]; u != -1; u = previa[u])
        ruta = tarea[u].nombre + " -> " + ruta;
    std::cout << "Duracion minima: " << fin(ultima) << " dias\n"
              << "Ruta determinante: " << ruta << '\n';
}
