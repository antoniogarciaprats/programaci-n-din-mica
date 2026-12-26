/* Ejemplo 7. Mochila 0/1 descendente: solo se resuelven los estados alcanzables. */
#include <stdio.h>
#include <stdlib.h>

enum { N = 5, CAP = 1000 };

static const int peso[N]  = {412, 305, 523, 218, 607};
static const int valor[N] = {9, 7, 12, 3, 14};

static int *memo;             /* (N+1)(CAP+1) celdas; -1 = estado sin resolver */
static int estados;           /* número de estados resueltos */

/* Mejor valor con los i primeros objetos y w unidades de capacidad libre. */
static int resolver(int i, int w) {
    if (i == 0) return 0;
    int *celda = &memo[i * (CAP + 1) + w];
    if (*celda >= 0) return *celda;
    estados++;
    int mejor = resolver(i - 1, w);
    if (peso[i - 1] <= w) {
        int con = resolver(i - 1, w - peso[i - 1]) + valor[i - 1];
        if (con > mejor) mejor = con;
    }
    return *celda = mejor;
}

int main(void) {
    const int total = (N + 1) * (CAP + 1);
    memo = malloc(total * sizeof *memo);
    if (memo == NULL) { perror("malloc"); return EXIT_FAILURE; }
    for (int c = 0; c < total; c++) memo[c] = -1;

    printf("Valor total: %d\n", resolver(N, CAP));
    printf("Celdas de la tabla completa: %d\n", total);
    printf("Estados resueltos          : %d\n", estados);
    free(memo);
    return 0;
}
