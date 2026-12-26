// Ejemplo 11. LCS en espacio lineal: algoritmo de Hirschberg.
#include <algorithm>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

long long celdas = 0;                       // celdas calculadas en total

// Última fila de la tabla LCS. Recibe iteradores, de modo que sirve también para
// recorrer las cadenas al revés con rbegin() y rend().
template <typename It>
std::vector<int> ultima_fila(It x0, It x1, It y0, It y1) {
    const std::size_t n = y1 - y0;
    std::vector<int> fila(n + 1, 0);
    for (It x = x0; x != x1; ++x) {
        int diagonal = 0;                   // valor de (i-1, j-1)
        for (std::size_t j = 1; j <= n; ++j) {
            const int arriba = fila[j];
            fila[j] = *x == y0[j - 1] ? diagonal + 1 : std::max(arriba, fila[j - 1]);
            diagonal = arriba;
            ++celdas;
        }
    }
    return fila;
}

std::string hirschberg(std::string_view x, std::string_view y) {
    if (x.empty() || y.empty()) return "";
    if (x.size() == 1)
        return y.find(x[0]) != std::string_view::npos ? std::string(x) : "";

    const std::string_view x1 = x.substr(0, x.size() / 2), x2 = x.substr(x.size() / 2);
    std::size_t corte = 0;
    {   // el bloque libera los dos vectores antes de las llamadas recursivas
        const auto izq = ultima_fila(x1.begin(), x1.end(), y.begin(), y.end());
        const auto der = ultima_fila(x2.rbegin(), x2.rend(), y.rbegin(), y.rend());
        const std::size_t n = y.size();
        for (std::size_t k = 1; k <= n; ++k)
            if (izq[k] + der[n - k] > izq[corte] + der[n - corte]) corte = k;
    }
    return hirschberg(x1, y.substr(0, corte)) + hirschberg(x2, y.substr(corte));
}

int main() {
    const std::string x = "ACCGGTCGAGTGCGCGGAAGCTTAGC";
    const std::string y = "GTCGTTCGGAATGCCGTTGCTAAC";

    const std::string s = hirschberg(x, y);
    const long long usadas = celdas;        // no se cuenta la comprobación
    const int control = ultima_fila(x.begin(), x.end(), y.begin(), y.end()).back();

    std::cout << "m = " << x.size() << ", n = " << y.size() << '\n';
    std::cout << "LCS     : " << s << '\n';
    std::cout << "Longitud: " << s.size() << " (comprobada: " << control << ")\n";
    std::cout << "Celdas calculadas: " << usadas
              << " (tabla completa: " << x.size() * y.size() << ")\n";
    std::cout << "Celdas en memoria: " << 2 * (y.size() + 1) << " como maximo\n";
}
