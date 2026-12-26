/* Ejemplo 8. Mochila ilimitada: cada tipo de objeto puede repetirse. */
#include <stdio.h>

enum { N = 4, CAP = 17 };

static const char *nombre[N] = {"Caja S", "Caja M", "Caja L", "Caja XL"};
static const int peso[N]  = {3, 5, 7, 9};
static const int valor[N] = {4, 8, 12, 15};

int main(void) {
    int v[CAP + 1], ultimo[CAP + 1], unidades[N] = {0};

    for (int w = 0; w <= CAP; w++) {
        v[w] = 0;
        ultimo[w] = -1;                         /* -1: no se añade ningún objeto */
        for (int i = 0; i < N; i++)
            if (peso[i] <= w && v[w - peso[i]] + valor[i] > v[w]) {
                v[w] = v[w - peso[i]] + valor[i];
                ultimo[w] = i;
            }
    }

    printf("w     :");
    for (int w = 0; w <= CAP; w++) printf("%3d", w);
    printf("\nvalor :");
    for (int w = 0; w <= CAP; w++) printf("%3d", v[w]);
    printf("\nultimo:");
    for (int w = 0; w <= CAP; w++) printf("%3d", ultimo[w]);
    printf("\nValor total: %d\n", v[CAP]);

    int w = CAP;
    while (ultimo[w] != -1) {
        unidades[ultimo[w]]++;
        w -= peso[ultimo[w]];
    }
    for (int i = 0; i < N; i++)
        if (unidades[i] > 0)
            printf("  %d x %s (peso %d, valor %d)\n",
                   unidades[i], nombre[i], peso[i], valor[i]);
    printf("Capacidad sobrante: %d\n", w);
    return 0;
}
