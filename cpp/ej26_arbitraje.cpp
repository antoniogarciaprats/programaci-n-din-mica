// Ejemplo 26. Arbitraje de divisas como búsqueda de un ciclo negativo.
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::vector<std::string> divisa = {"EUR", "USD", "GBP", "CHF"};
    // tasa[i][j]: unidades de j que se obtienen por una de i (datos ficticios).
    const std::vector<std::vector<double>> tasa = {
        {1.0000, 1.1000, 0.8500, 0.9600},
        {0.9050, 1.0000, 0.7750, 0.8700},
        {1.1700, 1.2850, 1.0000, 1.1450},
        {1.0350, 1.1400, 0.8650, 1.0000}
    };
    constexpr double EPS = 1e-12;
    const int n = divisa.size();
    std::vector<double> d(n, 0.0);
    std::vector<int> pred(n, -1);
    int x = -1;

    for (int pasada = 0; pasada < n; ++pasada) {
        x = -1;
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v) {
                const double w = -std::log(tasa[u][v]);   // producto > 1 <=> suma < 0
                if (u != v && d[u] + w < d[v] - EPS) {
                    d[v] = d[u] + w;
                    pred[v] = u;
                    x = v;
                }
            }
    }
    if (x == -1) { std::cout << "No hay oportunidad de arbitraje\n"; return 0; }

    for (int i = 0; i < n; ++i) x = pred[x];
    std::vector<int> ciclo{x};
    for (int v = pred[x]; v != x; v = pred[v]) ciclo.push_back(v);
    std::reverse(ciclo.begin(), ciclo.end());
    std::rotate(ciclo.begin(), std::min_element(ciclo.begin(), ciclo.end()), ciclo.end());

    double importe = 1000.0;
    std::cout << std::fixed << std::setprecision(2)
              << "Inicio: " << importe << ' ' << divisa[ciclo[0]] << '\n';
    for (std::size_t i = 0; i < ciclo.size(); ++i) {
        const int a = ciclo[i], b = ciclo[(i + 1) % ciclo.size()];
        importe *= tasa[a][b];
        std::cout << "  " << divisa[a] << " -> " << divisa[b] << " a "
                  << std::setprecision(4) << tasa[a][b] << ": "
                  << std::setprecision(2) << importe << ' ' << divisa[b] << '\n';
    }
    std::cout << "Ganancia: " << std::setprecision(3)
              << (importe / 1000.0 - 1.0) * 100.0 << " %\n";
}
