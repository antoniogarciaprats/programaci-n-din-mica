/* Ejemplo 23. Cierre transitivo: Warshall clásico y con filas de bits. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

enum { N = 6 };

static const char *modulo[N] = {"app", "web", "api", "datos", "log", "pruebas"};
static const int arco[][2] = {          /* {a, b}: el módulo a depende de b */
    {0, 1}, {0, 2}, {1, 2}, {2, 3}, {3, 4}, {5, 0}
};

static void warshall(int r[N][N]) {
    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++)
            for (int j = 0; j < N; j++)
                r[i][j] = r[i][j] || (r[i][k] && r[k][j]);
}

/* El bit j de fila[i] vale 1 si i alcanza j: se procesan 32 columnas a la vez. */
static void warshall_bits(uint32_t fila[N]) {
    for (int k = 0; k < N; k++)
        for (int i = 0; i < N; i++)
            if (fila[i] >> k & 1u) fila[i] |= fila[k];
}

int main(void) {
    int r[N][N];
    uint32_t fila[N];
    memset(r, 0, sizeof r);
    memset(fila, 0, sizeof fila);
    for (size_t a = 0; a < sizeof arco / sizeof arco[0]; a++) {
        r[arco[a][0]][arco[a][1]] = 1;
        fila[arco[a][0]] |= 1u << arco[a][1];
    }
    warshall(r);
    warshall_bits(fila);

    int iguales = 1;
    for (int i = 0; i < N; i++) {
        printf("%-8s", modulo[i]);
        for (int j = 0; j < N; j++) {
            printf(" %d", r[i][j]);
            if (r[i][j] != (int)(fila[i] >> j & 1u)) iguales = 0;
        }
        printf("   depende de:");
        for (int j = 0; j < N; j++) if (r[i][j]) printf(" %s", modulo[j]);
        printf("\n");
    }
    printf("Las dos versiones coinciden: %s\n", iguales ? "si" : "no");
    return 0;
}
