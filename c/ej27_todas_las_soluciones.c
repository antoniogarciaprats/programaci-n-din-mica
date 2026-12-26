/* Ejemplo 27. Todas las soluciones óptimas de una mochila 0/1. */
#include <stdio.h>

enum { N = 6, CAP = 10 };

static const char nombre[N] = {'A', 'B', 'C', 'D', 'E', 'F'};
static const int peso[N]  = {4, 3, 5, 2, 6, 1};
static const int valor[N] = {9, 7, 12, 4, 13, 2};

static int v[N + 1][CAP + 1];              /* valor óptimo */
static long long num[N + 1][CAP + 1];      /* cantidad de selecciones óptimas */

static void rellenar(void) {
    for (int w = 0; w <= CAP; w++) num[0][w] = 1;
    for (int i = 1; i <= N; i++)
        for (int w = 0; w <= CAP; w++) {
            int sin = v[i - 1][w];
            int con = peso[i - 1] <= w ? v[i - 1][w - peso[i - 1]] + valor[i - 1] : -1;
            v[i][w] = con > sin ? con : sin;
            if (sin == v[i][w]) num[i][w] += num[i - 1][w];
            if (con == v[i][w]) num[i][w] += num[i - 1][w - peso[i - 1]];
        }
}

/* Vuelta atrás guiada por la tabla: solo sigue las decisiones óptimas. */
static void enumerar(int i, int w, char elegidos[], int k) {
    if (i == 0) {
        printf("  {");
        for (int c = k - 1; c >= 0; c--) printf("%c%s", elegidos[c], c ? ", " : "");
        printf("}\n");
        return;
    }
    if (v[i][w] == v[i - 1][w]) enumerar(i - 1, w, elegidos, k);
    if (peso[i - 1] <= w && v[i][w] == v[i - 1][w - peso[i - 1]] + valor[i - 1]) {
        elegidos[k] = nombre[i - 1];
        enumerar(i - 1, w - peso[i - 1], elegidos, k + 1);
    }
}

int main(void) {
    char elegidos[N];
    rellenar();
    printf("Valor total: %d\n", v[N][CAP]);
    printf("Selecciones que lo alcanzan: %lld\n", num[N][CAP]);
    enumerar(N, CAP, elegidos, 0);
    return 0;
}
