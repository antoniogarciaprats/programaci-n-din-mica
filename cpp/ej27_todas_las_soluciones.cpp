// Ejemplo 27. Todas las soluciones óptimas de una mochila 0/1.
#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

struct Objeto { char nombre; int peso; int valor; };

int main() {
    const std::vector<Objeto> obj = {
        {'A', 4, 9}, {'B', 3, 7}, {'C', 5, 12}, {'D', 2, 4}, {'E', 6, 13}, {'F', 1, 2}
    };
    const int n = obj.size(), cap = 10;
    std::vector<std::vector<int>> v(n + 1, std::vector<int>(cap + 1, 0));
    std::vector<std::vector<long long>> num(n + 1, std::vector<long long>(cap + 1, 0));

    std::fill(num[0].begin(), num[0].end(), 1);     // una selección: la vacía
    for (int i = 1; i <= n; ++i) {
        const auto& o = obj[i - 1];
        for (int w = 0; w <= cap; ++w) {
            const int sin = v[i - 1][w];
            const int con = o.peso <= w ? v[i - 1][w - o.peso] + o.valor : -1;
            v[i][w] = std::max(sin, con);
            if (sin == v[i][w]) num[i][w] += num[i - 1][w];
            if (con == v[i][w]) num[i][w] += num[i - 1][w - o.peso];
        }
    }

    // Vuelta atrás guiada por la tabla: solo sigue las decisiones óptimas.
    std::string elegidos;
    std::function<void(int, int)> enumerar = [&](int i, int w) {
        if (i == 0) {
            std::cout << "  {";
            for (auto it = elegidos.rbegin(); it != elegidos.rend(); ++it)
                std::cout << (it == elegidos.rbegin() ? "" : ", ") << *it;
            std::cout << "}\n";
            return;
        }
        const auto& o = obj[i - 1];
        if (v[i][w] == v[i - 1][w]) enumerar(i - 1, w);
        if (o.peso <= w && v[i][w] == v[i - 1][w - o.peso] + o.valor) {
            elegidos.push_back(o.nombre);
            enumerar(i - 1, w - o.peso);
            elegidos.pop_back();
        }
    };

    std::cout << "Valor total: " << v[n][cap] << '\n';
    std::cout << "Selecciones que lo alcanzan: " << num[n][cap] << '\n';
    enumerar(n, cap);
}
