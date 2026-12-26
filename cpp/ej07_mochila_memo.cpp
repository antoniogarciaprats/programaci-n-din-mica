// Ejemplo 7. Mochila 0/1 descendente: solo se resuelven los estados alcanzables.
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

class MochilaMemo {
public:
    MochilaMemo(std::vector<int> peso, std::vector<int> valor, int cap)
        : peso_(std::move(peso)), valor_(std::move(valor)), cap_(cap) {}

    // Mejor valor con los i primeros objetos y w unidades de capacidad libre.
    int resolver(int i, int w) {
        if (i == 0) return 0;
        const long long clave = static_cast<long long>(i) * (cap_ + 1) + w;
        if (auto it = memo_.find(clave); it != memo_.end()) return it->second;
        int mejor = resolver(i - 1, w);
        if (peso_[i - 1] <= w)
            mejor = std::max(mejor, resolver(i - 1, w - peso_[i - 1]) + valor_[i - 1]);
        memo_.emplace(clave, mejor);
        return mejor;
    }

    std::size_t estados() const { return memo_.size(); }

private:
    std::vector<int> peso_, valor_;
    int cap_;
    std::unordered_map<long long, int> memo_;     // solo guarda lo resuelto
};

int main() {
    const int n = 5, cap = 1000;
    MochilaMemo m({412, 305, 523, 218, 607}, {9, 7, 12, 3, 14}, cap);

    std::cout << "Valor total: " << m.resolver(n, cap) << '\n';
    std::cout << "Celdas de la tabla completa: " << (n + 1) * (cap + 1) << '\n';
    std::cout << "Estados resueltos          : " << m.estados() << '\n';
}
