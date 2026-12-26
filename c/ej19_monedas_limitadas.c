/* Ejemplo 19. Cambio con existencias limitadas de cada moneda. */
#include <stdio.h>

enum { N = 5, MAX = 200, INF = 1000000 };

static const int moneda[N]      = {50, 20, 10, 5, 2};
static const int existencias[N] = { 1,  4,  0, 1, 5};

/* num[i][c]: mínimo de piezas para c con los i primeros tipos.
   uso[i][c]: unidades del tipo i que emplea esa solución. */
static int num[N + 1][MAX + 1], uso[N + 1][MAX + 1];

static void preparar(int cantidad) {
    for (int c = 1; c <= cantidad; c++) num[0][c] = INF;
    for (int i = 1; i <= N; i++)
        for (int c = 0; c <= cantidad; c++) {
            num[i][c] = INF;
            for (int u = 0; u <= existencias[i - 1] && u * moneda[i - 1] <= c; u++) {
                int total = num[i - 1][c - u * moneda[i - 1]] + u;
                if (total < num[i][c]) {
                    num[i][c] = total;
                    uso[i][c] = u;
                }
            }
        }
}

int main(void) {
    const int cantidades[] = {60, 77, 83, 3, 145};
    preparar(MAX);
    for (int q = 0; q < 5; q++) {
        int c = cantidades[q];
        if (num[N][c] >= INF) { printf("%3d: no hay cambio posible\n", c); continue; }
        printf("%3d: %d piezas =", c, num[N][c]);
        for (int i = N; i > 0; i--) {
            int u = uso[i][c];
            if (u > 0) printf(" %dx%d", u, moneda[i - 1]);
            c -= u * moneda[i - 1];
        }
        printf("\n");
    }
    return 0;
}
