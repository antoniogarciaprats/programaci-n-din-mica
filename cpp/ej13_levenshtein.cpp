// Ejemplo 13. Distancia de edición y secuencia de operaciones.
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

using Tabla = std::vector<std::vector<int>>;

Tabla distancia(const std::string& x, const std::string& y) {
    const std::size_t m = x.size(), n = y.size();
    Tabla d(m + 1, std::vector<int>(n + 1));
    std::iota(d[0].begin(), d[0].end(), 0);               // insertar j caracteres
    for (std::size_t i = 1; i <= m; ++i) {
        d[i][0] = static_cast<int>(i);                    // borrar i caracteres
        for (std::size_t j = 1; j <= n; ++j)
            d[i][j] = std::min({d[i - 1][j - 1] + (x[i - 1] != y[j - 1]),
                                d[i - 1][j] + 1,
                                d[i][j - 1] + 1});
    }
    return d;
}

std::vector<std::string> operaciones(const std::string& x, const std::string& y,
                                     const Tabla& d) {
    std::vector<std::string> ops;
    std::size_t i = x.size(), j = y.size();
    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 && d[i][j] == d[i - 1][j - 1] + (x[i - 1] != y[j - 1])) {
            --i; --j;
            if (x[i] == y[j]) ops.push_back(std::string("conservar  ") + x[i]);
            else ops.push_back(std::string("sustituir  ") + x[i] + " por " + y[j]);
        } else if (i > 0 && d[i][j] == d[i - 1][j] + 1) {
            ops.push_back(std::string("borrar     ") + x[--i]);
        } else {
            ops.push_back(std::string("insertar   ") + y[--j]);
        }
    }
    std::reverse(ops.begin(), ops.end());
    return ops;
}

int main() {
    const std::string x = "CARTERO", y = "CUADERNO";
    const Tabla d = distancia(x, y);

    std::cout << "       ";
    for (char c : y) std::cout << std::setw(3) << c;
    std::cout << '\n';
    for (std::size_t i = 0; i < d.size(); ++i) {
        std::cout << std::setw(3) << (i ? x[i - 1] : ' ') << ' ';
        for (int v : d[i]) std::cout << std::setw(3) << v;
        std::cout << '\n';
    }
    std::cout << "Distancia: " << d.back().back() << '\n';
    for (const auto& op : operaciones(x, y, d)) std::cout << "  " << op << '\n';
}
