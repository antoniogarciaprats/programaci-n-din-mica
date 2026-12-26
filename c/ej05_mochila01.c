/* Ejemplo 5. Mochila 0/1 con tabla completa y reconstrucción de la solución. */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    const char *nombre;
    int peso;
    int valor;
} Objeto;

/* Acceso a la celda (i,w) de una matriz almacenada por filas en un bloque. */
#define V(i, w) v[(size_t)(i) * (cap + 1) + (w)]

/* Devuelve la tabla v, donde V(i,w) es el valor óptimo con los i primeros objetos. */
static int *mochila(const Objeto obj[], int n, int cap) {
    int *v = calloc((size_t)(n + 1) * (cap + 1), sizeof *v);
    if (v == NULL) { perror("calloc"); exit(EXIT_FAILURE); }
    for (int i = 1; i <= n; i++) {
        int p = obj[i - 1].peso, b = obj[i - 1].valor;
        for (int w = 0; w <= cap; w++) {
            V(i, w) = V(i - 1, w);                          /* no se toma */
            if (p <= w && V(i - 1, w - p) + b > V(i, w))
                V(i, w) = V(i - 1, w - p) + b;              /* se toma */
        }
    }
    return v;
}

int main(void) {
    const Objeto obj[] = {
        {"Tableta", 4, 9}, {"Linterna", 3, 7}, {"Dron", 5, 12},
        {"Libro", 2, 3}, {"Proyector", 6, 14}
    };
    const int n = sizeof obj / sizeof obj[0], cap = 10;
    int *v = mochila(obj, n, cap);

    printf("i\\w ");
    for (int w = 0; w <= cap; w++) printf("%4d", w);
    printf("\n");
    for (int i = 0; i <= n; i++) {
        printf("%3d ", i);
        for (int w = 0; w <= cap; w++) printf("%4d", V(i, w));
        printf("\n");
    }

    printf("Valor total: %d\n", V(n, cap));
    int peso = 0;
    /* Si el valor cambia al pasar de la fila i a la i-1, el objeto i se tomó. */
    for (int i = n, w = cap; i > 0; i--)
        if (V(i, w) != V(i - 1, w)) {
            printf("  %-10s peso %d, valor %d\n",
                   obj[i - 1].nombre, obj[i - 1].peso, obj[i - 1].valor);
            w -= obj[i - 1].peso;
            peso += obj[i - 1].peso;
        }
    printf("Peso usado: %d de %d\n", peso, cap);
    free(v);
    return 0;
}
