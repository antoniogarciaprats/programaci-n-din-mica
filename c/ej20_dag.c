/* Ejemplo 20. Programación dinámica sobre un grafo acíclico: planificación. */
#include <stdio.h>

enum { N = 7, M = 9 };

typedef struct { int u, v; } Arco;

static const char *tarea[N] = {
    "Analisis", "Base datos", "Interfaz", "Servicio", "Pruebas", "Manual", "Entrega"
};
static const int dias[N] = {4, 3, 6, 5, 4, 2, 1};
static const Arco arco[M] = {            /* u debe terminar antes de empezar v */
    {0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}, {2, 5}, {4, 6}, {5, 6}, {0, 5}
};

int main(void) {
    int grado[N] = {0}, orden[N], cabeza = 0, cola = 0;
    int inicio[N] = {0}, previa[N];

    /* Orden topológico (Kahn): orden[] actúa a la vez como cola y resultado. */
    for (int a = 0; a < M; a++) grado[arco[a].v]++;
    for (int u = 0; u < N; u++) {
        previa[u] = -1;
        if (grado[u] == 0) orden[cola++] = u;
    }
    while (cabeza < cola) {
        int u = orden[cabeza++];
        for (int a = 0; a < M; a++) {
            if (arco[a].u != u) continue;
            int v = arco[a].v, fin = inicio[u] + dias[u];
            if (fin > inicio[v]) {       /* camino más largo hasta v */
                inicio[v] = fin;
                previa[v] = u;
            }
            if (--grado[v] == 0) orden[cola++] = v;
        }
    }
    if (cola < N) { fprintf(stderr, "El grafo contiene un ciclo\n"); return 1; }

    int ultima = 0;
    for (int i = 0; i < N; i++) {
        int u = orden[i];
        printf("%-10s inicio %2d, fin %2d\n", tarea[u], inicio[u], inicio[u] + dias[u]);
        if (inicio[u] + dias[u] > inicio[ultima] + dias[ultima]) ultima = u;
    }
    int ruta[N], k = 0;
    for (int u = ultima; u != -1; u = previa[u]) ruta[k++] = u;
    printf("Duracion minima: %d dias\nRuta determinante:", inicio[ultima] + dias[ultima]);
    while (k > 0) {
        printf(" %s", tarea[ruta[--k]]);
        if (k > 0) printf(" ->");
    }
    printf("\n");
    return 0;
}
