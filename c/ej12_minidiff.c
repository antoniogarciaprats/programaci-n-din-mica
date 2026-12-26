/* Ejemplo 12. Comparador de textos por líneas basado en la LCS. */
#include <stdio.h>
#include <string.h>

enum { M = 6, N = 7 };

static const char *antes[M] = {
    "servidor = produccion", "puerto = 8080", "cache = no",
    "hilos = 4", "registro = basico", "idioma = es"
};
static const char *despues[N] = {
    "servidor = produccion", "puerto = 8443", "tls = si",
    "hilos = 4", "registro = completo", "idioma = es", "zona = Europe/Madrid"
};

int main(void) {
    /* t[i][j]: longitud de la LCS de los sufijos antes[i..] y despues[j..]. */
    int t[M + 1][N + 1] = {{0}};
    for (int i = M - 1; i >= 0; i--)
        for (int j = N - 1; j >= 0; j--) {
            if (strcmp(antes[i], despues[j]) == 0)  t[i][j] = t[i + 1][j + 1] + 1;
            else if (t[i + 1][j] >= t[i][j + 1])    t[i][j] = t[i + 1][j];
            else                                    t[i][j] = t[i][j + 1];
        }

    int i = 0, j = 0, borradas = 0, nuevas = 0;
    while (i < M || j < N) {
        if (i < M && j < N && strcmp(antes[i], despues[j]) == 0) {
            printf("  %s\n", antes[i]);
            i++; j++;
        } else if (j == N || (i < M && t[i + 1][j] >= t[i][j + 1])) {
            printf("- %s\n", antes[i++]);
            borradas++;
        } else {
            printf("+ %s\n", despues[j++]);
            nuevas++;
        }
    }
    printf("Comunes: %d, borradas: %d, nuevas: %d\n", t[0][0], borradas, nuevas);
    return 0;
}
