/* Ejemplo 26. Arbitraje de divisas como búsqueda de un ciclo negativo. */
#include <stdio.h>
#include <math.h>

enum { N = 4 };

static const char *divisa[N] = {"EUR", "USD", "GBP", "CHF"};

/* tasa[i][j]: unidades de j que se obtienen por una de i (datos ficticios). */
static const double tasa[N][N] = {
    {1.0000, 1.1000, 0.8500, 0.9600},
    {0.9050, 1.0000, 0.7750, 0.8700},
    {1.1700, 1.2850, 1.0000, 1.1450},
    {1.0350, 1.1400, 0.8650, 1.0000}
};

int main(void) {
    const double EPS = 1e-12;
    double d[N] = {0.0};
    int pred[N], x = -1;
    for (int v = 0; v < N; v++) pred[v] = -1;

    for (int pasada = 0; pasada < N; pasada++) {
        x = -1;
        for (int u = 0; u < N; u++)
            for (int v = 0; v < N; v++) {
                double w = -log(tasa[u][v]);      /* producto > 1  <=>  suma < 0 */
                if (u != v && d[u] + w < d[v] - EPS) {
                    d[v] = d[u] + w;
                    pred[v] = u;
                    x = v;
                }
            }
    }
    if (x == -1) { printf("No hay oportunidad de arbitraje\n"); return 0; }

    for (int i = 0; i < N; i++) x = pred[x];
    int ciclo[N], k = 0, v = x, ini = 0;
    do { ciclo[k++] = v; v = pred[v]; } while (v != x);
    for (int i = 1; i < k; i++) if (ciclo[i] < ciclo[ini]) ini = i;

    double importe = 1000.0;
    printf("Inicio: %.2f %s\n", importe, divisa[ciclo[ini]]);
    for (int i = 0; i < k; i++) {                 /* ciclo[] está invertido */
        int a = ciclo[(ini - i + k) % k], b = ciclo[(ini - i - 1 + k) % k];
        importe *= tasa[a][b];
        printf("  %s -> %s a %.4f: %.2f %s\n",
               divisa[a], divisa[b], tasa[a][b], importe, divisa[b]);
    }
    printf("Ganancia: %.3f %%\n", (importe / 1000.0 - 1.0) * 100.0);
    return 0;
}
