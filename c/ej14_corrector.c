/* Ejemplo 14. Corrector: distancia de edición en dos filas con umbral. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { LARGO = 32, UMBRAL = 2 };

typedef struct { const char *palabra; int d; } Sugerencia;

static const char *diccionario[] = {
    "algoritmo", "logaritmo", "ritmo", "matriz", "matraz", "memoria",
    "mochila", "moneda", "grafo", "camino", "tabla", "estado"
};

/* Distancia de Levenshtein; devuelve limite+1 si se supera el límite. */
static int distancia(const char *x, const char *y, int limite) {
    int m = (int)strlen(x), n = (int)strlen(y);
    int filas[2][LARGO + 1], *previa = filas[0], *actual = filas[1];
    if (abs(m - n) > limite) return limite + 1;
    for (int j = 0; j <= n; j++) previa[j] = j;
    for (int i = 1; i <= m; i++) {
        int menor = actual[0] = i;
        for (int j = 1; j <= n; j++) {
            int v = previa[j - 1] + (x[i - 1] != y[j - 1]);
            if (previa[j] + 1 < v)     v = previa[j] + 1;
            if (actual[j - 1] + 1 < v) v = actual[j - 1] + 1;
            actual[j] = v;
            if (v < menor) menor = v;
        }
        if (menor > limite) return limite + 1;     /* ya no puede mejorar */
        int *aux = previa; previa = actual; actual = aux;
    }
    return previa[n] <= limite ? previa[n] : limite + 1;
}

/* Orden: primero la menor distancia; a igualdad, orden alfabético. */
static int comparar(const void *a, const void *b) {
    const Sugerencia *p = a, *q = b;
    return p->d != q->d ? p->d - q->d : strcmp(p->palabra, q->palabra);
}

int main(void) {
    const char *consultas[] = {"algortimo", "matris", "mocila", "grafico", "zzz"};
    enum { D = sizeof diccionario / sizeof diccionario[0],
           Q = sizeof consultas / sizeof consultas[0] };

    for (int q = 0; q < Q; q++) {
        Sugerencia s[D];
        int total = 0;
        for (int k = 0; k < D; k++) {
            int d = distancia(consultas[q], diccionario[k], UMBRAL);
            if (d <= UMBRAL) s[total++] = (Sugerencia){diccionario[k], d};
        }
        qsort(s, (size_t)total, sizeof s[0], comparar);
        printf("%s ->", consultas[q]);
        if (total == 0) printf(" sin sugerencias");
        for (int k = 0; k < total; k++) printf(" %s(%d)", s[k].palabra, s[k].d);
        printf("\n");
    }
    return 0;
}
