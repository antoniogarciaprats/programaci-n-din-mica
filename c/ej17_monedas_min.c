/* Ejemplo 17. Cambio con el menor número de monedas. */
#include <stdio.h>
#include <limits.h>

enum { CANTIDAD_MAX = 100, IMPOSIBLE = INT_MAX };

/* num[c]: mínimo de monedas para la cantidad c; ultima[c]: última moneda usada. */
static void cambio(const int moneda[], int n, int cantidad, int num[], int ultima[]) {
    num[0] = 0;
    for (int c = 1; c <= cantidad; c++) {
        num[c] = IMPOSIBLE;
        ultima[c] = 0;
        for (int i = 0; i < n; i++) {
            int d = moneda[i];
            if (d <= c && num[c - d] != IMPOSIBLE && num[c - d] + 1 < num[c]) {
                num[c] = num[c - d] + 1;
                ultima[c] = d;
            }
        }
    }
}

/* Estrategia voraz: siempre la mayor moneda posible (moneda[] ascendente). */
static int voraz(const int moneda[], int n, int cantidad) {
    int total = 0;
    for (int i = n - 1; i >= 0; i--) {
        total += cantidad / moneda[i];
        cantidad %= moneda[i];
    }
    return cantidad == 0 ? total : IMPOSIBLE;
}

static void resolver(const int moneda[], int n, int cantidad) {
    int num[CANTIDAD_MAX + 1], ultima[CANTIDAD_MAX + 1];
    cambio(moneda, n, cantidad, num, ultima);

    printf("Monedas {");
    for (int i = 0; i < n; i++) printf("%s%d", i ? ", " : "", moneda[i]);
    printf("}, cantidad %d\n", cantidad);

    int v = voraz(moneda, n, cantidad);
    if (v == IMPOSIBLE) printf("  Voraz   : no encuentra cambio\n");
    else                printf("  Voraz   : %d monedas\n", v);

    if (num[cantidad] == IMPOSIBLE) { printf("  Dinamica: imposible\n"); return; }
    printf("  Dinamica: %d monedas:", num[cantidad]);
    for (int c = cantidad; c > 0; c -= ultima[c]) printf(" %d", ultima[c]);
    printf("\n");
}

int main(void) {
    const int a[] = {1, 7, 10}, b[] = {4, 6, 9}, c[] = {1, 2, 5, 10, 20, 50};
    resolver(a, 3, 14);
    resolver(b, 3, 12);
    resolver(b, 3, 11);
    resolver(c, 6, 88);
    return 0;
}
