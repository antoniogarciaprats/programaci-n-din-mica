/** Ejemplo 1. Sucesión de Fibonacci: de la recursión pura al espacio constante. */
import java.util.Arrays;

public class Ej01Fibonacci {
    static final int N_MAX = 92;      // F(92) es el mayor término que cabe en long
    static long llamadas = 0;         // contador de invocaciones recursivas

    /** Versión 1: recursión directa. Repite subproblemas: coste exponencial. */
    static long fibPuro(int n) {
        llamadas++;
        return n < 2 ? n : fibPuro(n - 1) + fibPuro(n - 2);
    }

    /** Versión 2: descendente con memoria. El valor -1 significa «sin calcular». */
    static long fibMemo(int n, long[] memo) {
        llamadas++;
        if (n < 2) return n;
        if (memo[n] == -1) memo[n] = fibMemo(n - 1, memo) + fibMemo(n - 2, memo);
        return memo[n];
    }

    /** Versión 3: ascendente con tabla completa. */
    static long fibTabla(int n) {
        long[] t = new long[n + 2];
        t[1] = 1;
        for (int i = 2; i <= n; i++) t[i] = t[i - 1] + t[i - 2];
        return t[n];
    }

    /** Versión 4: ascendente que conserva solo los dos últimos valores. */
    static long fibDos(int n) {
        if (n == 0) return 0;
        long a = 0, b = 1;            // a = F(i-2), b = F(i-1)
        for (int i = 2; i <= n; i++) {
            long siguiente = a + b;
            a = b;
            b = siguiente;
        }
        return b;
    }

    public static void main(String[] args) {
        final int n = 30;
        long[] memo = new long[n + 1];
        Arrays.fill(memo, -1);

        System.out.println("n = " + n);
        long r = fibPuro(n);
        System.out.printf("Recursivo puro    : %d  (llamadas: %d)%n", r, llamadas);
        llamadas = 0;
        r = fibMemo(n, memo);
        System.out.printf("Con memoria       : %d  (llamadas: %d)%n", r, llamadas);
        System.out.printf("Tabla completa    : %d  (celdas: %d)%n", fibTabla(n), n + 1);
        System.out.printf("Dos variables     : %d  (celdas: 2)%n", fibDos(n));
        System.out.printf("Mayor valor exacto: F(%d) = %d%n", N_MAX, fibDos(N_MAX));
    }
}
