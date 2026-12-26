/* Ejemplo 15. Multiplicación encadenada de matrices: tabla y parentización. */
#include <stdio.h>
#include <limits.h>

enum { N = 5 };                       /* número de matrices */

/* La matriz A_i tiene dimensiones p[i-1] x p[i]. */
static const int p[N + 1] = {10, 40, 20, 25, 5, 30};

/* m[i][j]: coste mínimo de A_i...A_j; s[i][j]: posición del último producto. */
static void orden_optimo(long long m[N + 1][N + 1], int s[N + 1][N + 1]) {
    for (int i = 1; i <= N; i++) m[i][i] = 0;
    for (int largo = 2; largo <= N; largo++)
        for (int i = 1; i + largo - 1 <= N; i++) {
            int j = i + largo - 1;
            m[i][j] = LLONG_MAX;
            for (int k = i; k < j; k++) {
                long long c = m[i][k] + m[k + 1][j]
                            + (long long)p[i - 1] * p[k] * p[j];
                if (c < m[i][j]) { m[i][j] = c; s[i][j] = k; }
            }
        }
}

static void parentizar(int s[N + 1][N + 1], int i, int j) {
    if (i == j) { printf("A%d", i); return; }
    printf("(");
    parentizar(s, i, s[i][j]);
    printf(" x ");
    parentizar(s, s[i][j] + 1, j);
    printf(")");
}

int main(void) {
    long long m[N + 1][N + 1] = {{0}};
    int s[N + 1][N + 1] = {{0}};
    orden_optimo(m, s);

    printf("Costes m[i][j]:\n");
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= N; j++)
            if (j < i) printf("%8s", ".");
            else printf("%8lld", m[i][j]);
        printf("\n");
    }
    long long izquierda = 0;          /* producto de izquierda a derecha */
    for (int j = 2; j <= N; j++) izquierda += (long long)p[0] * p[j - 1] * p[j];

    printf("Orden optimo       : ");
    parentizar(s, 1, N);
    printf("\nCoste optimo       : %lld\n", m[1][N]);
    printf("De izquierda a der.: %lld\n", izquierda);
    return 0;
}
