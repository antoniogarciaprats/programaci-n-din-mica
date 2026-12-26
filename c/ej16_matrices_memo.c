/* Ejemplo 16. Cadena de matrices: recursión pura frente a memorización. */
#include <stdio.h>
#include <limits.h>

enum { MAX = 12 };

static int p[MAX + 1];
static long long memo[MAX + 1][MAX + 1];
static long long llamadas;

static long long puro(int i, int j) {
    llamadas++;
    if (i == j) return 0;
    long long mejor = LLONG_MAX;
    for (int k = i; k < j; k++) {
        long long c = puro(i, k) + puro(k + 1, j) + (long long)p[i - 1] * p[k] * p[j];
        if (c < mejor) mejor = c;
    }
    return mejor;
}

static long long con_memo(int i, int j) {
    llamadas++;
    if (i == j) return 0;
    if (memo[i][j] >= 0) return memo[i][j];
    long long mejor = LLONG_MAX;
    for (int k = i; k < j; k++) {
        long long c = con_memo(i, k) + con_memo(k + 1, j)
                    + (long long)p[i - 1] * p[k] * p[j];
        if (c < mejor) mejor = c;
    }
    return memo[i][j] = mejor;
}

int main(void) {
    for (int i = 0; i <= MAX; i++) p[i] = 5 + (i * 7) % 13;

    printf("%3s %8s %15s %15s\n", "n", "coste", "llamadas puras", "llamadas memo");
    for (int n = 2; n <= MAX; n += 2) {
        for (int i = 0; i <= MAX; i++)
            for (int j = 0; j <= MAX; j++) memo[i][j] = -1;
        llamadas = 0;
        long long coste = puro(1, n), puras = llamadas;
        llamadas = 0;
        if (con_memo(1, n) != coste) { fprintf(stderr, "Discrepancia\n"); return 1; }
        printf("%3d %8lld %15lld %15lld\n", n, coste, puras, llamadas);
    }
    return 0;
}
