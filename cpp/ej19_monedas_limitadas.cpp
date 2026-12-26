// Ejemplo 19. Cambio con existencias limitadas de cada moneda.
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

constexpr int INF = 1'000'000;

struct Tipo { int valor; int existencias; };

class Caja {
public:
    // num_[i][c]: mínimo de piezas para c con los i primeros tipos.
    // uso_[i][c]: unidades del tipo i que emplea esa solución.
    Caja(std::vector<Tipo> tipos, int maximo)
        : tipos_(std::move(tipos)),
          num_(tipos_.size() + 1, std::vector<int>(maximo + 1, INF)),
          uso_(tipos_.size() + 1, std::vector<int>(maximo + 1, 0)) {
        num_[0][0] = 0;
        for (std::size_t i = 1; i <= tipos_.size(); ++i) {
            const auto [d, hay] = tipos_[i - 1];
            for (int c = 0; c <= maximo; ++c)
                for (int u = 0; u <= hay && u * d <= c; ++u)
                    if (int total = num_[i - 1][c - u * d] + u; total < num_[i][c]) {
                        num_[i][c] = total;
                        uso_[i][c] = u;
                    }
        }
    }

    void cambio(int c) const {
        const std::size_t n = tipos_.size();
        std::cout << std::setw(3) << c << ": ";
        if (num_[n][c] >= INF) { std::cout << "no hay cambio posible\n"; return; }
        std::cout << num_[n][c] << " piezas =";
        for (std::size_t i = n; i > 0; --i) {
            const int u = uso_[i][c], d = tipos_[i - 1].valor;
            if (u > 0) std::cout << ' ' << u << 'x' << d;
            c -= u * d;
        }
        std::cout << '\n';
    }

private:
    std::vector<Tipo> tipos_;
    std::vector<std::vector<int>> num_, uso_;
};

int main() {
    const Caja caja({{50, 1}, {20, 4}, {10, 0}, {5, 1}, {2, 5}}, 200);
    for (int c : {60, 77, 83, 3, 145}) caja.cambio(c);
}
