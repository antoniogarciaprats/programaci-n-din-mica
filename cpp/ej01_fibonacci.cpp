// Ejemplo 1. Sucesión de Fibonacci: de la recursión pura al espacio constante.
#include <iostream>
#include <utility>
#include <vector>

constexpr int N_MAX = 92;       // F(92) es el mayor término que cabe en long long
long long llamadas = 0;         // contador de invocaciones recursivas

// Versión 1: recursión directa. Repite subproblemas: coste exponencial.
long long fib_puro(int n) {
    ++llamadas;
    return n < 2 ? n : fib_puro(n - 1) + fib_puro(n - 2);
}

// Versión 2: descendente con memoria. El valor -1 significa «sin calcular».
long long fib_memo(int n, std::vector<long long>& memo) {
    ++llamadas;
    if (n < 2) return n;
    if (memo[n] == -1) memo[n] = fib_memo(n - 1, memo) + fib_memo(n - 2, memo);
    return memo[n];
}

// Versión 3: ascendente con tabla completa.
long long fib_tabla(int n) {
    std::vector<long long> t(n + 2);
    t[1] = 1;
    for (int i = 2; i <= n; ++i) t[i] = t[i - 1] + t[i - 2];
    return t[n];
}

// Versión 4: ascendente que conserva solo los dos últimos valores.
long long fib_dos(int n) {
    if (n == 0) return 0;
    long long a = 0, b = 1;     // a = F(i-2), b = F(i-1)
    for (int i = 2; i <= n; ++i) a = std::exchange(b, a + b);
    return b;
}

int main() {
    const int n = 30;
    std::vector<long long> memo(n + 1, -1);

    std::cout << "n = " << n << '\n';
    long long r = fib_puro(n);
    std::cout << "Recursivo puro    : " << r << "  (llamadas: " << llamadas << ")\n";
    llamadas = 0;
    r = fib_memo(n, memo);
    std::cout << "Con memoria       : " << r << "  (llamadas: " << llamadas << ")\n";
    std::cout << "Tabla completa    : " << fib_tabla(n) << "  (celdas: " << n + 1 << ")\n";
    std::cout << "Dos variables     : " << fib_dos(n) << "  (celdas: 2)\n";
    std::cout << "Mayor valor exacto: F(" << N_MAX << ") = " << fib_dos(N_MAX) << '\n';
}
