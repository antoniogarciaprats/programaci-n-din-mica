/* Ejemplo 13. Distancia de edición y secuencia de operaciones. */
#include <stdio.h>
#include <string.h>

enum { MAX = 32 };

static int minimo3(int a, int b, int c) {
    int m = a < b ? a : b;
    return m < c ? m : c;
}

static void distancia(const char *x, const char *y, int d[MAX][MAX]) {
    int m = (int)strlen(x), n = (int)strlen(y);
    for (int i = 0; i <= m; i++) d[i][0] = i;      /* borrar i caracteres */
    for (int j = 0; j <= n; j++) d[0][j] = j;      /* insertar j caracteres */
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) {
            int sustituir = x[i - 1] == y[j - 1] ? 0 : 1;
            d[i][j] = minimo3(d[i - 1][j - 1] + sustituir,
                              d[i - 1][j] + 1,
                              d[i][j - 1] + 1);
        }
}

/* Escribe las operaciones en orden, de izquierda a derecha. */
static void operaciones(const char *x, const char *y, int d[MAX][MAX], int i, int j) {
    if (i == 0 && j == 0) return;
    if (i > 0 && j > 0 && d[i][j] == d[i - 1][j - 1] + (x[i - 1] != y[j - 1])) {
        operaciones(x, y, d, i - 1, j - 1);
        if (x[i - 1] == y[j - 1]) printf("  conservar  %c\n", x[i - 1]);
        else printf("  sustituir  %c por %c\n", x[i - 1], y[j - 1]);
    } else if (i > 0 && d[i][j] == d[i - 1][j] + 1) {
        operaciones(x, y, d, i - 1, j);
        printf("  borrar     %c\n", x[i - 1]);
    } else {
        operaciones(x, y, d, i, j - 1);
        printf("  insertar   %c\n", y[j - 1]);
    }
}

int main(void) {
    const char *x = "CARTERO", *y = "CUADERNO";
    int d[MAX][MAX], m = (int)strlen(x), n = (int)strlen(y);

    distancia(x, y, d);
    printf("       ");
    for (int j = 0; j < n; j++) printf("%3c", y[j]);
    printf("\n");
    for (int i = 0; i <= m; i++) {
        printf("%3c ", i ? x[i - 1] : ' ');
        for (int j = 0; j <= n; j++) printf("%3d", d[i][j]);
        printf("\n");
    }
    printf("Distancia: %d\n", d[m][n]);
    operaciones(x, y, d, m, n);
    return 0;
}
