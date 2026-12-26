/* Ejemplo 18. Número de formas de pagar: combinaciones y secuencias. */
#include <stdio.h>

enum { MAX = 1000 };

/* Moneda en el bucle exterior: 1+2 y 2+1 cuentan como una sola forma. */
static long long combinaciones(const int moneda[], int n, int cantidad, int traza) {
    long long f[MAX + 1] = {1};                 /* f[0] = 1: no usar monedas */
    for (int i = 0; i < n; i++) {
        for (int c = moneda[i]; c <= cantidad; c++)
            f[c] += f[c - moneda[i]];
        if (traza) {
            printf("  hasta %2d:", moneda[i]);
            for (int c = 0; c <= cantidad; c++) printf("%4lld", f[c]);
            printf("\n");
        }
    }
    return f[cantidad];
}

/* Cantidad en el bucle exterior: 1+2 y 2+1 cuentan como formas distintas. */
static long long secuencias(const int moneda[], int n, int cantidad) {
    long long f[MAX + 1] = {1};
    for (int c = 1; c <= cantidad; c++)
        for (int i = 0; i < n; i++)
            if (moneda[i] <= c) f[c] += f[c - moneda[i]];
    return f[cantidad];
}

int main(void) {
    const int m[] = {1, 2, 5};
    const int euro[] = {1, 2, 5, 10, 20, 50, 100, 200};

    printf("Monedas {1, 2, 5}, cantidad 10\n");
    long long comb = combinaciones(m, 3, 10, 1);
    printf("Combinaciones: %lld\n", comb);
    printf("Secuencias   : %lld\n", secuencias(m, 3, 10));
    printf("Formas de pagar 5 euros con monedas: %lld\n",
           combinaciones(euro, 8, 500, 0));
    return 0;
}
