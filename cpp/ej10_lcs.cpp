// Ejemplo 10. Subsecuencia común más larga (LCS) con tabla y reconstrucción.
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using Tabla = std::vector<std::vector<int>>;

Tabla lcs_tabla(const std::string& x, const std::string& y) {
    Tabla t(x.size() + 1, std::vector<int>(y.size() + 1, 0));
    for (std::size_t i = 1; i <= x.size(); ++i)
        for (std::size_t j = 1; j <= y.size(); ++j)
            t[i][j] = x[i - 1] == y[j - 1] ? t[i - 1][j - 1] + 1
                                           : std::max(t[i - 1][j], t[i][j - 1]);
    return t;
}

// Recorre la tabla desde la esquina final y recoge los caracteres comunes.
std::string lcs_reconstruir(const Tabla& t, const std::string& x, const std::string& y) {
    std::string s;
    std::size_t i = x.size(), j = y.size();
    while (t[i][j] > 0) {
        if (x[i - 1] == y[j - 1]) { s.push_back(x[i - 1]); --i; --j; }
        else if (t[i - 1][j] >= t[i][j - 1]) --i;
        else --j;
    }
    std::reverse(s.begin(), s.end());
    return s;
}

int main() {
    const std::string x = "PROGRAMAR", y = "ORGANIGRAMA";
    const Tabla t = lcs_tabla(x, y);

    std::cout << "       ";
    for (char c : y) std::cout << std::setw(3) << c;
    std::cout << '\n';
    for (std::size_t i = 0; i < t.size(); ++i) {
        std::cout << std::setw(3) << (i ? x[i - 1] : ' ') << ' ';
        for (int v : t[i]) std::cout << std::setw(3) << v;
        std::cout << '\n';
    }
    std::cout << "Longitud: " << t[x.size()][y.size()] << '\n';
    std::cout << "LCS     : " << lcs_reconstruir(t, x, y) << '\n';
}
