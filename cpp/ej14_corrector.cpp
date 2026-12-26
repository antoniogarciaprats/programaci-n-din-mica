// Ejemplo 14. Corrector: distancia de edición en dos filas con umbral.
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

// Distancia de Levenshtein; resultado vacío si se supera el límite.
std::optional<int> distancia(const std::string& x, const std::string& y, int limite) {
    const int m = x.size(), n = y.size();
    if (std::abs(m - n) > limite) return std::nullopt;
    std::vector<int> previa(n + 1), actual(n + 1);
    std::iota(previa.begin(), previa.end(), 0);
    for (int i = 1; i <= m; ++i) {
        actual[0] = i;
        for (int j = 1; j <= n; ++j)
            actual[j] = std::min({previa[j - 1] + (x[i - 1] != y[j - 1]),
                                  previa[j] + 1,
                                  actual[j - 1] + 1});
        if (*std::min_element(actual.begin(), actual.end()) > limite)
            return std::nullopt;                        // ya no puede mejorar
        std::swap(previa, actual);
    }
    if (previa[n] > limite) return std::nullopt;
    return previa[n];
}

int main() {
    const std::vector<std::string> diccionario = {
        "algoritmo", "logaritmo", "ritmo", "matriz", "matraz", "memoria",
        "mochila", "moneda", "grafo", "camino", "tabla", "estado"
    };
    const int umbral = 2;

    for (const std::string consulta : {"algortimo", "matris", "mocila", "grafico", "zzz"}) {
        std::vector<std::pair<int, std::string>> sugerencias;
        for (const auto& palabra : diccionario)
            if (auto d = distancia(consulta, palabra, umbral))
                sugerencias.emplace_back(*d, palabra);
        std::sort(sugerencias.begin(), sugerencias.end());   // distancia y alfabeto

        std::cout << consulta << " ->";
        if (sugerencias.empty()) std::cout << " sin sugerencias";
        for (const auto& [d, palabra] : sugerencias)
            std::cout << ' ' << palabra << '(' << d << ')';
        std::cout << '\n';
    }
}
