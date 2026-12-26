// Ejemplo 5. Mochila 0/1 con tabla completa y reconstrucción de la solución.
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

struct Objeto { std::string nombre; int peso; int valor; };
using Tabla = std::vector<std::vector<int>>;

// v[i][w]: valor óptimo con los i primeros objetos y capacidad w.
Tabla mochila(const std::vector<Objeto>& obj, int cap) {
    Tabla v(obj.size() + 1, std::vector<int>(cap + 1, 0));
    for (std::size_t i = 1; i <= obj.size(); ++i) {
        const auto& o = obj[i - 1];
        for (int w = 0; w <= cap; ++w) {
            v[i][w] = v[i - 1][w];                                       // no se toma
            if (o.peso <= w)
                v[i][w] = std::max(v[i][w], v[i - 1][w - o.peso] + o.valor); // se toma
        }
    }
    return v;
}

// Si el valor cambia al pasar de la fila i a la i-1, el objeto i se tomó.
std::vector<Objeto> elegidos(const Tabla& v, const std::vector<Objeto>& obj, int w) {
    std::vector<Objeto> lista;
    for (std::size_t i = obj.size(); i > 0; --i)
        if (v[i][w] != v[i - 1][w]) {
            lista.push_back(obj[i - 1]);
            w -= obj[i - 1].peso;
        }
    return lista;
}

int main() {
    const std::vector<Objeto> obj = {
        {"Tableta", 4, 9}, {"Linterna", 3, 7}, {"Dron", 5, 12},
        {"Libro", 2, 3}, {"Proyector", 6, 14}
    };
    const int cap = 10;
    const Tabla v = mochila(obj, cap);

    std::cout << "i\\w ";
    for (int w = 0; w <= cap; ++w) std::cout << std::setw(4) << w;
    std::cout << '\n';
    for (std::size_t i = 0; i < v.size(); ++i) {
        std::cout << std::setw(3) << i << ' ';
        for (int x : v[i]) std::cout << std::setw(4) << x;
        std::cout << '\n';
    }

    std::cout << "Valor total: " << v[obj.size()][cap] << '\n';
    int peso = 0;
    for (const auto& o : elegidos(v, obj, cap)) {
        std::cout << "  " << std::left << std::setw(10) << o.nombre << std::right
                  << " peso " << o.peso << ", valor " << o.valor << '\n';
        peso += o.peso;
    }
    std::cout << "Peso usado: " << peso << " de " << cap << '\n';
}
