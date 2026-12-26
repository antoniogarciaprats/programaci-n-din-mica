/* Ejemplo 1. Sucesión de Fibonacci: de la recursión pura al espacio constante. */
#include <stdio.h>

#define N_MAX 92              /* F(92) es el mayor término que cabe en long long */

static long long llamadas;    /* contador de invocaciones a las funciones recursivas */

/* Versión 1: recursión directa. Repite subproblemas: coste exponencial. */
static long long fib_puro(int n) {
    llamadas++;
    if (n < 2) return n;
    return fib_puro(n - 1) + fib_puro(n - 2);
}

/* Versión 2: descendente con memoria. memo[i] == -1 significa «sin calcular». */
static long long fib_memo(int n, long long memo[]) {
    llamadas++;
    if (n < 2) return n;
    if (memo[n] != -1) return memo[n];
    memo[n] = fib_memo(n - 1, memo) + fib_memo(n - 2, memo);
    return memo[n];
}

/* Versión 3: ascendente con tabla completa. */
static long long fib_tabla(int n) {
    long long t[N_MAX + 1] = {0, 1};
    for (int i = 2; i <= n; i++)
        t[i] = t[i - 1] + t[i - 2];
    return t[n];
}

/* Versión 4: ascendente que conserva solo los dos últimos valores. */
static long long fib_dos(int n) {
    long long a = 0, b = 1;            /* a = F(i-2), b = F(i-1) */
    if (n == 0) return 0;
    for (int i = 2; i <= n; i++) {     /* no se calcula ningún término de más */
        long long siguiente = a + b;
        a = b;
        b = siguiente;
    }
    return b;
}

int main(void) {
    const int n = 30;
    long long memo[N_MAX + 1], r;

    for (int i = 0; i <= N_MAX; i++) memo[i] = -1;

    printf("n = %d\n", n);
    llamadas = 0;
    r = fib_puro(n);
    printf("Recursivo puro    : %lld  (llamadas: %lld)\n", r, llamadas);
    llamadas = 0;
    r = fib_memo(n, memo);
    printf("Con memoria       : %lld  (llamadas: %lld)\n", r, llamadas);
    printf("Tabla completa    : %lld  (celdas: %d)\n", fib_tabla(n), n + 1);
    printf("Dos variables     : %lld  (celdas: 2)\n", fib_dos(n));
    printf("Mayor valor exacto: F(%d) = %lld\n", N_MAX, fib_dos(N_MAX));
    return 0;
}
