/* Ejemplo 3. Corte de varillas: ingreso máximo y lista de cortes. */
#include <stdio.h>

enum { L_MAX = 8, N = 10 };

/* precio[k] = precio de venta de una pieza de longitud k (1 <= k <= L_MAX) */
static const int precio[L_MAX + 1] = {0, 2, 4, 9, 13, 14, 17, 20, 24};

/* Descendente. memo[n] == -1 indica que el subproblema aún no se ha resuelto. */
static int ingreso_memo(int n, int memo[]) {
    if (n == 0) return 0;
    if (memo[n] >= 0) return memo[n];
    int mejor = 0;
    for (int k = 1; k <= n && k <= L_MAX; k++) {
        int candidato = precio[k] + ingreso_memo(n - k, memo);
        if (candidato > mejor) mejor = candidato;
    }
    return memo[n] = mejor;
}

/* Ascendente. r[j]: ingreso óptimo; corte[j]: longitud de la primera pieza. */
static void ingreso_tabla(int n, int r[], int corte[]) {
    r[0] = corte[0] = 0;
    for (int j = 1; j <= n; j++) {
        r[j] = -1;
        for (int k = 1; k <= j && k <= L_MAX; k++)
            if (precio[k] + r[j - k] > r[j]) {
                r[j] = precio[k] + r[j - k];
                corte[j] = k;
            }
    }
}

int main(void) {
    int memo[N + 1], r[N + 1], corte[N + 1];

    for (int j = 0; j <= N; j++) memo[j] = -1;
    ingreso_tabla(N, r, corte);

    printf("longitud: ");
    for (int j = 0; j <= N; j++) printf("%4d", j);
    printf("\ningreso : ");
    for (int j = 0; j <= N; j++) printf("%4d", r[j]);
    printf("\ncorte   : ");
    for (int j = 0; j <= N; j++) printf("%4d", corte[j]);

    printf("\nIngreso (descendente): %d\n", ingreso_memo(N, memo));
    printf("Ingreso (ascendente) : %d\n", r[N]);
    printf("Piezas:");
    for (int n = N; n > 0; n -= corte[n]) printf(" %d", corte[n]);
    printf("\n");
    return 0;
}
