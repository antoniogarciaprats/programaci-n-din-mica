// Ejemplo 15. Multiplicación encadenada de matrices: tabla y parentización.
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

template <typename T> using Matriz = std::vector<std::vector<T>>;

struct Plan { Matriz<long long> m; Matriz<int> s; };

// m[i][j]: coste mínimo de A_i...A_j; s[i][j]: posición del último producto.
Plan orden_optimo(const std::vector<int>& p) {
    const int n = p.size() - 1;
    Plan r{Matriz<long long>(n + 1, std::vector<long long>(n + 1, 0)),
           Matriz<int>(n + 1, std::vector<int>(n + 1, 0))};
    for (int largo = 2; largo <= n; ++largo)
        for (int i = 1; i + largo - 1 <= n; ++i) {
            const int j = i + largo - 1;
            r.m[i][j] = std::numeric_limits<long long>::max();
            for (int k = i; k < j; ++k) {
                const long long c = r.m[i][k] + r.m[k + 1][j] + 1LL * p[i - 1] * p[k] * p[j];
                if (c < r.m[i][j]) { r.m[i][j] = c; r.s[i][j] = k; }
            }
        }
    return r;
}

std::string parentizar(const Matriz<int>& s, int i, int j) {
    if (i == j) return "A" + std::to_string(i);
    return "(" + parentizar(s, i, s[i][j]) + " x " + parentizar(s, s[i][j] + 1, j) + ")";
}

int main() {
    const std::vector<int> p = {10, 40, 20, 25, 5, 30};      // A_i: p[i-1] x p[i]
    const int n = p.size() - 1;
    const auto [m, s] = orden_optimo(p);

    std::cout << "Costes m[i][j]:\n";
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            std::cout << std::setw(8);
            if (j < i) std::cout << '.';
            else       std::cout << m[i][j];
        }
        std::cout << '\n';
    }
    long long izquierda = 0;                      // producto de izquierda a derecha
    for (int j = 2; j <= n; ++j) izquierda += 1LL * p[0] * p[j - 1] * p[j];

    std::cout << "Orden optimo       : " << parentizar(s, 1, n) << '\n';
    std::cout << "Coste optimo       : " << m[1][n] << '\n';
    std::cout << "De izquierda a der.: " << izquierda << '\n';
}
