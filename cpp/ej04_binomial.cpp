// Ejemplo 4. Coeficientes binomiales: de dos dimensiones a una.
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

long long llamadas = 0;

long long binomial_puro(int n, int k) {
    ++llamadas;
    if (k == 0 || k == n) return 1;
    return binomial_puro(n - 1, k - 1) + binomial_puro(n - 1, k);
}

long long binomial_2d(int n, int k) {
    std::vector<std::vector<long long>> t(n + 1, std::vector<long long>(k + 1, 0));
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= std::min(i, k); ++j)
            t[i][j] = (j == 0 || j == i) ? 1 : t[i - 1][j - 1] + t[i - 1][j];
    return t[n][k];
}

// Una sola fila. El recorrido de j es descendente para no perder t[j-1].
long long binomial_1d(int n, int k, bool traza = false) {
    std::vector<long long> t(k + 1, 0);
    t[0] = 1;
    for (int i = 1; i <= n; ++i) {
        for (int j = std::min(i, k); j >= 1; --j) t[j] += t[j - 1];
        if (traza) {
            std::cout << "  i = " << i << ':';
            for (long long x : t) std::cout << std::setw(4) << x;
            std::cout << '\n';
        }
    }
    return t[k];
}

int main() {
    const int n = 20, k = 10;
    std::cout << "Vector tras procesar cada fila, C(6,3):\n";
    const long long c63 = binomial_1d(6, 3, true);
    std::cout << "Resultado: " << c63 << "\n\n";

    const long long r = binomial_puro(n, k);
    std::cout << "C(" << n << ',' << k << ")\n";
    std::cout << "Recursivo puro: " << r << "  (llamadas: " << llamadas << ")\n";
    std::cout << "Tabla 2D      : " << binomial_2d(n, k)
              << "  (celdas: " << (n + 1) * (k + 1) << ")\n";
    std::cout << "Vector 1D     : " << binomial_1d(n, k)
              << "  (celdas: " << k + 1 << ")\n";
}
