// Ejemplo 18. Número de formas de pagar: combinaciones y secuencias.
#include <iomanip>
#include <iostream>
#include <vector>

// Moneda en el bucle exterior: 1+2 y 2+1 cuentan como una sola forma.
long long combinaciones(const std::vector<int>& monedas, int cantidad, bool traza = false) {
    std::vector<long long> f(cantidad + 1, 0);
    f[0] = 1;                                   // una forma: no usar monedas
    for (int d : monedas) {
        for (int c = d; c <= cantidad; ++c) f[c] += f[c - d];
        if (traza) {
            std::cout << "  hasta " << std::setw(2) << d << ':';
            for (long long x : f) std::cout << std::setw(4) << x;
            std::cout << '\n';
        }
    }
    return f[cantidad];
}

// Cantidad en el bucle exterior: 1+2 y 2+1 cuentan como formas distintas.
long long secuencias(const std::vector<int>& monedas, int cantidad) {
    std::vector<long long> f(cantidad + 1, 0);
    f[0] = 1;
    for (int c = 1; c <= cantidad; ++c)
        for (int d : monedas)
            if (d <= c) f[c] += f[c - d];
    return f[cantidad];
}

int main() {
    const std::vector<int> m = {1, 2, 5};
    const std::vector<int> euro = {1, 2, 5, 10, 20, 50, 100, 200};

    std::cout << "Monedas {1, 2, 5}, cantidad 10\n";
    const long long comb = combinaciones(m, 10, true);
    std::cout << "Combinaciones: " << comb << '\n';
    std::cout << "Secuencias   : " << secuencias(m, 10) << '\n';
    std::cout << "Formas de pagar 5 euros con monedas: " << combinaciones(euro, 500) << '\n';
}
