/* Ejemplo 9. Suma de subconjuntos: reparto equilibrado de tareas en dos equipos. */
#include <stdio.h>
#include <stdlib.h>

enum { N = 7, NADIE = -1, BASE = -2 };

static const int horas[N] = {13, 7, 21, 4, 18, 9, 5};

int main(void) {
    int total = 0, en_a[N] = {0};
    for (int i = 0; i < N; i++) total += horas[i];
    int mitad = total / 2;

    /* primero[s]: tarea con la que se alcanzó la suma s por primera vez. */
    int *primero = malloc((size_t)(mitad + 1) * sizeof *primero);
    if (primero == NULL) { perror("malloc"); return EXIT_FAILURE; }
    for (int s = 0; s <= mitad; s++) primero[s] = NADIE;
    primero[0] = BASE;

    for (int i = 0; i < N; i++)
        for (int s = mitad; s >= horas[i]; s--)
            if (primero[s] == NADIE && primero[s - horas[i]] != NADIE)
                primero[s] = i;

    int suma = mitad;                       /* mayor suma alcanzable <= mitad */
    while (primero[suma] == NADIE) suma--;

    for (int s = suma; s > 0; s -= horas[primero[s]]) en_a[primero[s]] = 1;

    printf("Total de horas: %d\n", total);
    printf("Equipo A (%d h):", suma);
    for (int i = 0; i < N; i++) if (en_a[i]) printf(" %d", horas[i]);
    printf("\nEquipo B (%d h):", total - suma);
    for (int i = 0; i < N; i++) if (!en_a[i]) printf(" %d", horas[i]);
    printf("\nDiferencia: %d\n", total - 2 * suma);
    free(primero);
    return 0;
}
