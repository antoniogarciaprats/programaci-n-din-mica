// Ejemplo 6. Mochila 0/1 con un vector: importancia del sentido del recorrido.
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>

constexpr int CAP = 10;
const std::vector<int> peso  = {4, 3, 5, 2, 6};
const std::vector<int> valor = {9, 7, 12, 3, 14};

void mostrar(const std::vector<int>& v) {
    for (int x : v) std::cout << std::setw(4) << x;
    std::cout << '\n';
}

// Correcto: capacidades en orden descendente.
int mochila_descendente() {
    std::vector<int> v(CAP + 1, 0);
    for (std::size_t i = 0; i < peso.size(); ++i) {
        for (int w = CAP; w >= peso[i]; --w)
            v[w] = std::max(v[w], v[w - peso[i]] + valor[i]);
        mostrar(v);
    }
    return v[CAP];
}

// Incorrecto para 0/1: el orden ascendente reutiliza el objeto recién añadido.
int mochila_ascendente() {
    std::vector<int> v(CAP + 1, 0);
    for (std::size_t i = 0; i < peso.size(); ++i) {
        for (int w = peso[i]; w <= CAP; ++w)
            v[w] = std::max(v[w], v[w - peso[i]] + valor[i]);
        mostrar(v);
    }
    return v[CAP];
}

int main() {
    std::cout << "Recorrido descendente (mochila 0/1):\n";
    const int bien = mochila_descendente();
    std::cout << "Recorrido ascendente (repite objetos):\n";
    const int mal = mochila_ascendente();
    std::cout << "Resultado descendente: " << bien << '\n';
    std::cout << "Resultado ascendente : " << mal << '\n';
}
