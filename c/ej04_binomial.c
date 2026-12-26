/* Ejemplo 4. Coeficientes binomiales: de dos dimensiones a una. */
#include <stdio.h>
#include <stdlib.h>

static long long llamadas;

static long long binomial_puro(int n, int k) {
    llamadas++;
    if (k == 0 || k == n) return 1;
    return binomial_puro(n - 1, k - 1) + binomial_puro(n - 1, k);
}

/* Tabla bidimensional guardada en un único bloque de (n+1)(k+1) celdas. */
static long long binomial_2d(int n, int k) {
    size_t ancho = (size_t)k + 1;
    long long *t = calloc(((size_t)n + 1) * ancho, sizeof *t);
    if (t == NULL) { perror("calloc"); exit(EXIT_FAILURE); }
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= k && j <= i; j++)
            t[i * ancho + j] = (j == 0 || j == i) ? 1
                : t[(i - 1) * ancho + j - 1] + t[(i - 1) * ancho + j];
    long long resultado = t[n * ancho + k];
    free(t);
    return resultado;
}

/* Una sola fila. El recorrido de j es descendente para no perder t[j-1]. */
static long long binomial_1d(int n, int k, int traza) {
    long long *t = calloc((size_t)k + 1, sizeof *t);
    if (t == NULL) { perror("calloc"); exit(EXIT_FAILURE); }
    t[0] = 1;
    for (int i = 1; i <= n; i++) {
        for (int j = (i < k ? i : k); j >= 1; j--)
            t[j] += t[j - 1];
        if (traza) {
            printf("  i = %d:", i);
            for (int j = 0; j <= k; j++) printf("%4lld", t[j]);
            printf("\n");
        }
    }
    long long resultado = t[k];
    free(t);
    return resultado;
}

int main(void) {
    const int n = 20, k = 10;
    printf("Vector tras procesar cada fila, C(6,3):\n");
    printf("Resultado: %lld\n\n", binomial_1d(6, 3, 1));

    long long r = binomial_puro(n, k);
    printf("C(%d,%d)\n", n, k);
    printf("Recursivo puro: %lld  (llamadas: %lld)\n", r, llamadas);
    printf("Tabla 2D      : %lld  (celdas: %d)\n", binomial_2d(n, k), (n + 1) * (k + 1));
    printf("Vector 1D     : %lld  (celdas: %d)\n", binomial_1d(n, k, 0), k + 1);
    return 0;
}
