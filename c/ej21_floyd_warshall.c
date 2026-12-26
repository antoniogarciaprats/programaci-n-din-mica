/* Ejemplo 21. Floyd-Warshall con reconstrucción de caminos. */
#include <stdio.h>

enum { N = 5, INF = 1000000000 };

static int d[N][N] = {                   /* inicialmente, los pesos de los arcos */
    {  0,   6, INF,   2, INF},
    {INF,   0,   3, INF, INF},
    {INF, INF,   0, INF,   4},
    {INF,   3,   9,   0,  12},
    {  5, INF,  -2, INF,   0}
};
static int sig[N][N];                    /* primer nodo tras i camino de j */

static void floyd_warshall(void) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) sig[i][j] = d[i][j] < INF ? j : -1;
    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++) {
            if (d[i][k] == INF) continue;
            for (int j = 0; j < N; j++)
                if (d[k][j] != INF && d[i][k] + d[k][j] < d[i][j]) {
                    d[i][j] = d[i][k] + d[k][j];
                    sig[i][j] = sig[i][k];
                }
        }
}

static void mostrar(const char *titulo, int a[N][N]) {
    printf("%s\n", titulo);
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            if (a[i][j] == INF) printf("%5s", "INF");
            else printf("%5d", a[i][j]);
        printf("\n");
    }
}

static void camino(int i, int j) {
    printf("%d -> %d (coste %d): %d", i, j, d[i][j], i);
    while (i != j) {
        i = sig[i][j];
        printf(" -> %d", i);
    }
    printf("\n");
}

int main(void) {
    mostrar("Matriz de pesos:", d);
    floyd_warshall();
    mostrar("Distancias minimas:", d);
    mostrar("Siguiente nodo:", sig);
    camino(0, 2);
    camino(3, 0);
    camino(2, 1);
    return 0;
}
