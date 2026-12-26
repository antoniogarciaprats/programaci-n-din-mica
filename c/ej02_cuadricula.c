/* Ejemplo 2. Camino de coste mínimo en una cuadrícula (derecha o abajo). */
#include <stdio.h>

enum { F = 4, C = 5 };

static const int coste[F][C] = {
    {3, 1, 4, 2, 8},
    {2, 9, 1, 3, 1},
    {5, 2, 7, 1, 6},
    {4, 3, 2, 5, 1}
};

/* Descendente: mínimo coste para llegar de (0,0) a (i,j). memo = 0: pendiente. */
static int minimo_memo(int i, int j, int memo[F][C]) {
    if (i == 0 && j == 0) return coste[0][0];
    if (memo[i][j] != 0) return memo[i][j];
    int mejor;
    if (i == 0)      mejor = minimo_memo(0, j - 1, memo);
    else if (j == 0) mejor = minimo_memo(i - 1, 0, memo);
    else {
        int arriba = minimo_memo(i - 1, j, memo);
        int izquierda = minimo_memo(i, j - 1, memo);
        mejor = arriba <= izquierda ? arriba : izquierda;
    }
    return memo[i][j] = mejor + coste[i][j];
}

/* Ascendente: rellena d (costes) y dir (decisión: 'A' arriba, 'I' izquierda). */
static void minimo_tabla(int d[F][C], char dir[F][C]) {
    for (int i = 0; i < F; i++)
        for (int j = 0; j < C; j++) {
            if (i == 0 && j == 0) {
                d[i][j] = coste[i][j];
                dir[i][j] = '*';
            } else if (j == 0 || (i > 0 && d[i - 1][j] <= d[i][j - 1])) {
                d[i][j] = d[i - 1][j] + coste[i][j];
                dir[i][j] = 'A';
            } else {
                d[i][j] = d[i][j - 1] + coste[i][j];
                dir[i][j] = 'I';
            }
        }
}

/* Reconstruye el camino retrocediendo hasta el origen antes de escribir. */
static void escribir_camino(char dir[F][C], int i, int j) {
    if (dir[i][j] == 'A') escribir_camino(dir, i - 1, j);
    if (dir[i][j] == 'I') escribir_camino(dir, i, j - 1);
    printf(" (%d,%d)", i, j);
}

int main(void) {
    int memo[F][C] = {{0}}, d[F][C];
    char dir[F][C];

    minimo_tabla(d, dir);
    printf("Tabla de costes acumulados:\n");
    for (int i = 0; i < F; i++) {
        for (int j = 0; j < C; j++) printf("%4d", d[i][j]);
        printf("\n");
    }
    printf("Coste (descendente): %d\n", minimo_memo(F - 1, C - 1, memo));
    printf("Coste (ascendente) : %d\n", d[F - 1][C - 1]);
    printf("Camino:");
    escribir_camino(dir, F - 1, C - 1);
    printf("\n");
    return 0;
}
