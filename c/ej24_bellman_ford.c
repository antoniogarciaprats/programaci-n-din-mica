/* Ejemplo 24. Bellman-Ford con parada anticipada y reconstrucción de caminos. */
#include <stdio.h>
#include <stdbool.h>

enum { N = 6, M = 9, INF = 1000000000 };

typedef struct { int u, v, w; } Arco;

static const Arco arco[M] = {
    {4, 5, 2}, {3, 4, 1}, {1, 3, 3}, {2, 1, -4}, {0, 1, 7},
    {0, 2, 6}, {2, 4, 9}, {1, 4, 5}, {3, 5, 8}
};

/* Devuelve false si hay un ciclo negativo alcanzable desde el origen. */
static bool bellman_ford(int origen, int d[], int pred[]) {
    for (int v = 0; v < N; v++) { d[v] = INF; pred[v] = -1; }
    d[origen] = 0;
    for (int pasada = 1; pasada <= N; pasada++) {
        bool cambio = false;
        for (int a = 0; a < M; a++) {
            int u = arco[a].u, v = arco[a].v, w = arco[a].w;
            if (d[u] != INF && d[u] + w < d[v]) {
                d[v] = d[u] + w;
                pred[v] = u;
                cambio = true;
            }
        }
        if (!cambio) {
            printf("Pasada %d: sin cambios, fin\n", pasada);
            return true;
        }
        printf("Pasada %d:", pasada);
        for (int v = 0; v < N; v++)
            if (d[v] == INF) printf("%5s", "INF");
            else printf("%5d", d[v]);
        printf("\n");
    }
    return false;                        /* la pasada N aún mejoró algo */
}

static void escribir_camino(const int pred[], int v) {
    if (pred[v] != -1) {
        escribir_camino(pred, pred[v]);
        printf(" -> ");
    }
    printf("%d", v);
}

int main(void) {
    int d[N], pred[N];
    if (!bellman_ford(0, d, pred)) {
        printf("Existe un ciclo negativo alcanzable\n");
        return 1;
    }
    for (int v = 0; v < N; v++) {
        printf("Hasta %d: coste %3d, camino ", v, d[v]);
        escribir_camino(pred, v);
        printf("\n");
    }
    return 0;
}
