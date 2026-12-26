// Ejemplo 12. Comparador de textos por líneas basado en la LCS.
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using Lineas = std::vector<std::string>;

int main() {
    const Lineas antes = {
        "servidor = produccion", "puerto = 8080", "cache = no",
        "hilos = 4", "registro = basico", "idioma = es"
    };
    const Lineas despues = {
        "servidor = produccion", "puerto = 8443", "tls = si", "hilos = 4",
        "registro = completo", "idioma = es", "zona = Europe/Madrid"
    };
    const int m = antes.size(), n = despues.size();

    // t[i][j]: longitud de la LCS de los sufijos antes[i..] y despues[j..].
    std::vector<std::vector<int>> t(m + 1, std::vector<int>(n + 1, 0));
    for (int i = m - 1; i >= 0; --i)
        for (int j = n - 1; j >= 0; --j)
            t[i][j] = antes[i] == despues[j] ? t[i + 1][j + 1] + 1
                                             : std::max(t[i + 1][j], t[i][j + 1]);

    int i = 0, j = 0, borradas = 0, nuevas = 0;
    while (i < m || j < n) {
        if (i < m && j < n && antes[i] == despues[j]) {
            std::cout << "  " << antes[i] << '\n';
            ++i; ++j;
        } else if (j == n || (i < m && t[i + 1][j] >= t[i][j + 1])) {
            std::cout << "- " << antes[i++] << '\n';
            ++borradas;
        } else {
            std::cout << "+ " << despues[j++] << '\n';
            ++nuevas;
        }
    }
    std::cout << "Comunes: " << t[0][0] << ", borradas: " << borradas
              << ", nuevas: " << nuevas << '\n';
}
