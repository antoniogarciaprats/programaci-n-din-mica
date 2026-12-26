// Ejemplo 9. Suma de subconjuntos: reparto equilibrado de tareas en dos equipos.
#include <iostream>
#include <numeric>
#include <optional>
#include <string>
#include <vector>

int main() {
    const std::vector<int> horas = {13, 7, 21, 4, 18, 9, 5};
    const int n = horas.size();
    const int total = std::accumulate(horas.begin(), horas.end(), 0);
    const int mitad = total / 2;

    // primero[s]: tarea con la que se alcanzó la suma s por primera vez.
    std::vector<std::optional<int>> primero(mitad + 1);
    primero[0] = -1;                          // la suma 0 no necesita tareas
    for (int i = 0; i < n; ++i)
        for (int s = mitad; s >= horas[i]; --s)
            if (!primero[s] && primero[s - horas[i]]) primero[s] = i;

    int suma = mitad;                         // mayor suma alcanzable <= mitad
    while (!primero[suma]) --suma;

    std::vector<bool> en_a(n, false);
    for (int s = suma; s > 0; s -= horas[*primero[s]]) en_a[*primero[s]] = true;

    auto listar = [&](const std::string& equipo, int h, bool grupo) {
        std::cout << "Equipo " << equipo << " (" << h << " h):";
        for (int i = 0; i < n; ++i)
            if (en_a[i] == grupo) std::cout << ' ' << horas[i];
        std::cout << '\n';
    };
    std::cout << "Total de horas: " << total << '\n';
    listar("A", suma, true);
    listar("B", total - suma, false);
    std::cout << "Diferencia: " << total - 2 * suma << '\n';
}
