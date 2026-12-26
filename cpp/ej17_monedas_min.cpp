// Ejemplo 17. Cambio con el menor número de monedas.
#include <iostream>
#include <limits>
#include <optional>
#include <vector>

constexpr int IMPOSIBLE = std::numeric_limits<int>::max();

// Devuelve las monedas del cambio óptimo o nada si no existe.
std::optional<std::vector<int>> cambio(const std::vector<int>& monedas, int cantidad) {
    std::vector<int> num(cantidad + 1, IMPOSIBLE), ultima(cantidad + 1, 0);
    num[0] = 0;
    for (int c = 1; c <= cantidad; ++c)
        for (int d : monedas)
            if (d <= c && num[c - d] != IMPOSIBLE && num[c - d] + 1 < num[c]) {
                num[c] = num[c - d] + 1;
                ultima[c] = d;
            }
    if (num[cantidad] == IMPOSIBLE) return std::nullopt;
    std::vector<int> usadas;
    for (int c = cantidad; c > 0; c -= ultima[c]) usadas.push_back(ultima[c]);
    return usadas;
}

// Estrategia voraz: siempre la mayor moneda posible (monedas en orden ascendente).
std::optional<int> voraz(const std::vector<int>& monedas, int cantidad) {
    int total = 0;
    for (auto it = monedas.rbegin(); it != monedas.rend(); ++it) {
        total += cantidad / *it;
        cantidad %= *it;
    }
    if (cantidad != 0) return std::nullopt;
    return total;
}

void resolver(const std::vector<int>& monedas, int cantidad) {
    std::cout << "Monedas {";
    for (std::size_t i = 0; i < monedas.size(); ++i)
        std::cout << (i ? ", " : "") << monedas[i];
    std::cout << "}, cantidad " << cantidad << '\n';

    if (auto v = voraz(monedas, cantidad)) std::cout << "  Voraz   : " << *v << " monedas\n";
    else std::cout << "  Voraz   : no encuentra cambio\n";

    if (auto usadas = cambio(monedas, cantidad)) {
        std::cout << "  Dinamica: " << usadas->size() << " monedas:";
        for (int d : *usadas) std::cout << ' ' << d;
        std::cout << '\n';
    } else {
        std::cout << "  Dinamica: imposible\n";
    }
}

int main() {
    resolver({1, 7, 10}, 14);
    resolver({4, 6, 9}, 12);
    resolver({4, 6, 9}, 11);
    resolver({1, 2, 5, 10, 20, 50}, 88);
}
