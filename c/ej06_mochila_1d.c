/* Ejemplo 6. Mochila 0/1 con un vector: importancia del sentido del recorrido. */
#include <stdio.h>
#include <string.h>

enum { N = 5, CAP = 10 };

static const int peso[N]  = {4, 3, 5, 2, 6};
static const int valor[N] = {9, 7, 12, 3, 14};

static int maximo(int a, int b) { return a > b ? a : b; }

static void mostrar(const int v[]) {
    for (int w = 0; w <= CAP; w++) printf("%4d", v[w]);
    printf("\n");
}

/* Correcto: capacidades en orden descendente. */
static int mochila_descendente(void) {
    int v[CAP + 1];
    memset(v, 0, sizeof v);
    for (int i = 0; i < N; i++) {
        for (int w = CAP; w >= peso[i]; w--)
            v[w] = maximo(v[w], v[w - peso[i]] + valor[i]);
        mostrar(v);
    }
    return v[CAP];
}

/* Incorrecto para 0/1: el orden ascendente reutiliza el objeto recién añadido. */
static int mochila_ascendente(void) {
    int v[CAP + 1];
    memset(v, 0, sizeof v);
    for (int i = 0; i < N; i++) {
        for (int w = peso[i]; w <= CAP; w++)
            v[w] = maximo(v[w], v[w - peso[i]] + valor[i]);
        mostrar(v);
    }
    return v[CAP];
}

int main(void) {
    printf("Recorrido descendente (mochila 0/1):\n");
    int bien = mochila_descendente();
    printf("Recorrido ascendente (repite objetos):\n");
    int mal = mochila_ascendente();
    printf("Resultado descendente: %d\n", bien);
    printf("Resultado ascendente : %d\n", mal);
    return 0;
}
