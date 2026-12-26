// Ejemplo 16. Cadena de matrices: recursión pura frente a memorización.
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

class Cadena {
public:
    explicit Cadena(std::vector<int> p)
        : p_(std::move(p)), memo_(p_.size(), std::vector<long long>(p_.size(), -1)) {}

    long long llamadas = 0;

    long long puro(int i, int j) {
        ++llamadas;
        if (i == j) return 0;
        long long mejor = std::numeric_limits<long long>::max();
        for (int k = i; k < j; ++k)
            mejor = std::min(mejor, puro(i, k) + puro(k + 1, j) + producto(i, k, j));
        return mejor;
    }

    long long con_memo(int i, int j) {
        ++llamadas;
        if (i == j) return 0;
        if (memo_[i][j] >= 0) return memo_[i][j];
        long long mejor = std::numeric_limits<long long>::max();
        for (int k = i; k < j; ++k)
            mejor = std::min(mejor, con_memo(i, k) + con_memo(k + 1, j) + producto(i, k, j));
        return memo_[i][j] = mejor;
    }

private:
    long long producto(int i, int k, int j) const { return 1LL * p_[i - 1] * p_[k] * p_[j]; }
    std::vector<int> p_;
    std::vector<std::vector<long long>> memo_;
};

int main() {
    std::cout << std::setw(3) << "n" << ' ' << std::setw(8) << "coste" << ' '
              << std::setw(15) << "llamadas puras" << ' '
              << std::setw(15) << "llamadas memo" << '\n';
    for (int n = 2; n <= 12; n += 2) {
        std::vector<int> p(n + 1);
        for (int i = 0; i <= n; ++i) p[i] = 5 + (i * 7) % 13;
        Cadena a(p), b(p);
        const long long coste = a.puro(1, n);
        if (b.con_memo(1, n) != coste) throw std::logic_error("Discrepancia");
        std::cout << std::setw(3) << n << ' ' << std::setw(8) << coste << ' '
                  << std::setw(15) << a.llamadas << ' '
                  << std::setw(15) << b.llamadas << '\n';
    }
}
