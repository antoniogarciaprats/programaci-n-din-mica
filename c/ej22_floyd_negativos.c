/* Ejemplo 22. Floyd-Warshall con detección de ciclos negativos. */
#include <stdio.h>

enum { N = 6, INF = 1000000000 };

typedef struct { int u, v, w; } Arco;

static const Arco arco[] = {
    {0, 1, 4}, {1, 2, 1}, {2, 3, -5}, {3, 1, 2}, {3, 4, 6}, {5, 0, 3}, {5, 4, 7}
};

int main(void) {
    int d[N][N];
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) d[i][j] = i == j ? 0 : INF;
    for (size_t a = 0; a < sizeof arco / sizeof arco[0]; a++)
        d[arco[a].u][arco[a].v] = arco[a].w;

    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                if (d[i][k] != INF && d[k][j] != INF && d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];

    /* Un valor negativo en la diagonal revela un ciclo negativo. */
    int en_ciclo[N];
    printf("Nodos en ciclos negativos:");
    for (int k = 0; k < N; k++) {
        en_ciclo[k] = d[k][k] < 0;
        if (en_ciclo[k]) printf(" %d", k);
    }
    printf("\n");

    /* i -> t -> j con t en un ciclo negativo: la distancia no está acotada. */
    int sin_cota[N][N] = {{0}};
    for (int t = 0; t < N; t++)
        for (int i = 0; en_ciclo[t] && i < N; i++)
            for (int j = 0; j < N; j++)
                if (d[i][t] != INF && d[t][j] != INF) sin_cota[i][j] = 1;

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            if (sin_cota[i][j])      printf("%6s", "-INF");
            else if (d[i][j] == INF) printf("%6s", "INF");
            else                     printf("%6d", d[i][j]);
        printf("\n");
    }
    return 0;
}
