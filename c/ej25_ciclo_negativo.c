/* Ejemplo 25. Extracción de un ciclo negativo con Bellman-Ford. */
#include <stdio.h>

enum { MAX = 16 };

typedef struct { int u, v, w; } Arco;

/* Guarda en ciclo[] los nodos de un ciclo negativo y devuelve cuántos son (0 si
   no hay). Empezar con d = 0 equivale a añadir un origen unido a todos los nodos. */
static int ciclo_negativo(const Arco arco[], int m, int n, int ciclo[]) {
    int d[MAX] = {0}, pred[MAX], x = -1;
    for (int v = 0; v < n; v++) pred[v] = -1;
    for (int pasada = 0; pasada < n; pasada++) {
        x = -1;
        for (int a = 0; a < m; a++)
            if (d[arco[a].u] + arco[a].w < d[arco[a].v]) {
                d[arco[a].v] = d[arco[a].u] + arco[a].w;
                pred[arco[a].v] = arco[a].u;
                x = arco[a].v;
            }
        if (x == -1) return 0;                    /* estabilizado: no hay ciclo */
    }
    for (int i = 0; i < n; i++) x = pred[x];      /* garantiza estar en el ciclo */

    int k = 0, v = x;
    do { ciclo[k++] = v; v = pred[v]; } while (v != x);
    for (int i = 0, j = k - 1; i < j; i++, j--) { /* sentido de los arcos */
        int aux = ciclo[i]; ciclo[i] = ciclo[j]; ciclo[j] = aux;
    }
    return k;
}

static int peso(const Arco arco[], int m, int u, int v) {
    for (int a = 0; a < m; a++) if (arco[a].u == u && arco[a].v == v) return arco[a].w;
    return 0;
}

static void analizar(const char *nombre, const Arco arco[], int m, int n) {
    int ciclo[MAX], k = ciclo_negativo(arco, m, n, ciclo), total = 0, ini = 0;
    if (k == 0) { printf("%s: sin ciclos negativos\n", nombre); return; }
    for (int i = 1; i < k; i++) if (ciclo[i] < ciclo[ini]) ini = i;
    printf("%s: %d", nombre, ciclo[ini]);
    for (int i = 0; i < k; i++) {
        int u = ciclo[(ini + i) % k], v = ciclo[(ini + i + 1) % k];
        total += peso(arco, m, u, v);
        printf(" -> %d", v);
    }
    printf("  (peso %d)\n", total);
}

int main(void) {
    const Arco g1[] = {{0,1,3}, {1,2,4}, {2,3,-6}, {3,4,1}, {4,2,2}, {3,1,1}, {4,5,5}};
    const Arco g2[] = {{0,1,3}, {1,2,4}, {2,3,-6}, {3,4,1}, {4,2,6}, {3,1,3}, {4,5,5}};
    analizar("Grafo 1", g1, 7, 6);
    analizar("Grafo 2", g2, 7, 6);
    return 0;
}
