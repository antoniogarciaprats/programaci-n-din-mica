/* Ejemplo 11. LCS en espacio lineal: algoritmo de Hirschberg. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long long celdas;                   /* celdas calculadas en total */

static int *reservar(size_t n) {
    int *p = calloc(n, sizeof *p);
    if (p == NULL) { perror("calloc"); exit(EXIT_FAILURE); }
    return p;
}

/* Última fila de la tabla LCS de x[0..m) e y[0..n). Con inverso != 0 las dos
   cadenas se leen de derecha a izquierda. Quien llama libera el vector. */
static int *ultima_fila(const char *x, int m, const char *y, int n, int inverso) {
    int *fila = reservar((size_t)n + 1);
    for (int i = 1; i <= m; i++) {
        int diagonal = 0;                  /* valor de (i-1, j-1) */
        char cx = inverso ? x[m - i] : x[i - 1];
        for (int j = 1; j <= n; j++) {
            int arriba = fila[j];
            char cy = inverso ? y[n - j] : y[j - 1];
            if (cx == cy)                   fila[j] = diagonal + 1;
            else if (fila[j - 1] > arriba)  fila[j] = fila[j - 1];
            diagonal = arriba;
            celdas++;
        }
    }
    return fila;
}

/* Añade a destino una LCS de x[0..m) e y[0..n). destino debe ser una cadena. */
static void hirschberg(const char *x, int m, const char *y, int n, char *destino) {
    if (m == 0 || n == 0) return;
    if (m == 1) {
        if (memchr(y, x[0], (size_t)n) != NULL) strncat(destino, x, 1);
        return;
    }
    int medio = m / 2, corte = 0;
    int *izq = ultima_fila(x, medio, y, n, 0);
    int *der = ultima_fila(x + medio, m - medio, y, n, 1);
    for (int k = 1; k <= n; k++)
        if (izq[k] + der[n - k] > izq[corte] + der[n - corte]) corte = k;
    free(izq);
    free(der);
    hirschberg(x, medio, y, corte, destino);
    hirschberg(x + medio, m - medio, y + corte, n - corte, destino);
}

int main(void) {
    const char *x = "ACCGGTCGAGTGCGCGGAAGCTTAGC";
    const char *y = "GTCGTTCGGAATGCCGTTGCTAAC";
    int m = (int)strlen(x), n = (int)strlen(y);
    char *s = calloc((size_t)(m < n ? m : n) + 1, 1);
    if (s == NULL) { perror("calloc"); return EXIT_FAILURE; }

    hirschberg(x, m, y, n, s);
    int *fila = ultima_fila(x, m, y, n, 0);
    celdas -= (long long)m * n;            /* no se cuenta la comprobación */

    printf("m = %d, n = %d\n", m, n);
    printf("LCS     : %s\n", s);
    printf("Longitud: %d (comprobada: %d)\n", (int)strlen(s), fila[n]);
    printf("Celdas calculadas: %lld (tabla completa: %d)\n", celdas, m * n);
    printf("Celdas en memoria: %d como maximo\n", 2 * (n + 1));
    free(fila);
    free(s);
    return 0;
}
