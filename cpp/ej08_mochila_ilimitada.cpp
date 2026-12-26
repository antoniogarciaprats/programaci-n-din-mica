// Ejemplo 8. Mochila ilimitada: cada tipo de objeto puede repetirse.
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

struct Tipo { std::string nombre; int peso; int valor; };

void mostrar(const std::string& etiqueta, const std::vector<int>& v) {
    std::cout << etiqueta;
    for (int x : v) std::cout << std::setw(3) << x;
    std::cout << '\n';
}

int main() {
    const std::vector<Tipo> tipos = {
        {"Caja S", 3, 4}, {"Caja M", 5, 8}, {"Caja L", 7, 12}, {"Caja XL", 9, 15}
    };
    const int cap = 17, n = tipos.size();
    std::vector<int> v(cap + 1, 0), ultimo(cap + 1, -1), eje(cap + 1), unidades(n, 0);

    for (int w = 0; w <= cap; ++w) {
        eje[w] = w;
        for (int i = 0; i < n; ++i) {
            const auto& t = tipos[i];
            if (t.peso <= w && v[w - t.peso] + t.valor > v[w]) {
                v[w] = v[w - t.peso] + t.valor;
                ultimo[w] = i;
            }
        }
    }
    mostrar("w     :", eje);
    mostrar("valor :", v);
    mostrar("ultimo:", ultimo);
    std::cout << "Valor total: " << v[cap] << '\n';

    int w = cap;
    while (ultimo[w] != -1) {
        ++unidades[ultimo[w]];
        w -= tipos[ultimo[w]].peso;
    }
    for (int i = 0; i < n; ++i)
        if (unidades[i] > 0)
            std::cout << "  " << unidades[i] << " x " << tipos[i].nombre << " (peso "
                      << tipos[i].peso << ", valor " << tipos[i].valor << ")\n";
    std::cout << "Capacidad sobrante: " << w << '\n';
}
