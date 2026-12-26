/* Ejemplo 10. Subsecuencia común más larga (LCS) con tabla y reconstrucción. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define T(i, j) t[(size_t)(i) * (n + 1) + (j)]

static int *lcs_tabla(const char *x, const char *y) {
    size_t m = strlen(x), n = strlen(y);
    int *t = calloc((m + 1) * (n + 1), sizeof *t);
    if (t == NULL) { perror("calloc"); exit(EXIT_FAILURE); }
    for (size_t i = 1; i <= m; i++)
        for (size_t j = 1; j <= n; j++) {
            if (x[i - 1] == y[j - 1])            T(i, j) = T(i - 1, j - 1) + 1;
            else if (T(i - 1, j) >= T(i, j - 1)) T(i, j) = T(i - 1, j);
            else                                 T(i, j) = T(i, j - 1);
        }
    return t;
}

/* Escribe en destino una LCS. Se rellena de atrás hacia delante. */
static void lcs_reconstruir(const int *t, const char *x, const char *y, char *destino) {
    size_t i = strlen(x), j = strlen(y), n = j;
    int k = T(i, j);
    destino[k] = '\0';
    while (k > 0) {
        if (x[i - 1] == y[j - 1]) { destino[--k] = x[i - 1]; i--; j--; }
        else if (T(i - 1, j) >= T(i, j - 1)) i--;
        else j--;
    }
}

int main(void) {
    const char *x = "PROGRAMAR", *y = "ORGANIGRAMA";
    size_t m = strlen(x), n = strlen(y);
    int *t = lcs_tabla(x, y);
    char *s = malloc((size_t)T(m, n) + 1);
    if (s == NULL) { perror("malloc"); return EXIT_FAILURE; }
    lcs_reconstruir(t, x, y, s);

    printf("       ");
    for (size_t j = 0; j < n; j++) printf("%3c", y[j]);
    printf("\n");
    for (size_t i = 0; i <= m; i++) {
        printf("%3c ", i ? x[i - 1] : ' ');
        for (size_t j = 0; j <= n; j++) printf("%3d", T(i, j));
        printf("\n");
    }
    printf("Longitud: %d\n", T(m, n));
    printf("LCS     : %s\n", s);
    free(s);
    free(t);
    return 0;
}
