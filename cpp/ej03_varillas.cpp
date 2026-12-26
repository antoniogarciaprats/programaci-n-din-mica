// Ejemplo 3. Corte de varillas: ingreso máximo y lista de cortes.
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

// precio[k] = precio de venta de una pieza de longitud k
const std::vector<int> precio = {0, 2, 4, 9, 13, 14, 17, 20, 24};

int mayor_pieza(int n) { return std::min(n, static_cast<int>(precio.size()) - 1); }

// Descendente. memo[n] == -1 indica que el subproblema aún no se ha resuelto.
int ingreso_memo(int n, std::vector<int>& memo) {
    if (n == 0) return 0;
    if (memo[n] >= 0) return memo[n];
    int mejor = 0;
    for (int k = 1; k <= mayor_pieza(n); ++k)
        mejor = std::max(mejor, precio[k] + ingreso_memo(n - k, memo));
    return memo[n] = mejor;
}

struct Plan { std::vector<int> ingreso, corte; };

// Ascendente. corte[j] es la longitud de la primera pieza de una varilla de j.
Plan ingreso_tabla(int n) {
    Plan p{std::vector<int>(n + 1, 0), std::vector<int>(n + 1, 0)};
    for (int j = 1; j <= n; ++j)
        for (int k = 1; k <= mayor_pieza(j); ++k)
            if (int v = precio[k] + p.ingreso[j - k]; v > p.ingreso[j]) {
                p.ingreso[j] = v;
                p.corte[j] = k;
            }
    return p;
}

void mostrar(const std::string& etiqueta, const std::vector<int>& v) {
    std::cout << etiqueta;
    for (int x : v) std::cout << std::setw(4) << x;
    std::cout << '\n';
}

int main() {
    const int n = 10;
    std::vector<int> memo(n + 1, -1), longitud(n + 1);
    const Plan p = ingreso_tabla(n);
    for (int j = 0; j <= n; ++j) longitud[j] = j;

    mostrar("longitud: ", longitud);
    mostrar("ingreso : ", p.ingreso);
    mostrar("corte   : ", p.corte);
    std::cout << "Ingreso (descendente): " << ingreso_memo(n, memo) << '\n';
    std::cout << "Ingreso (ascendente) : " << p.ingreso[n] << '\n';
    std::cout << "Piezas:";
    for (int r = n; r > 0; r -= p.corte[r]) std::cout << ' ' << p.corte[r];
    std::cout << '\n';
}
