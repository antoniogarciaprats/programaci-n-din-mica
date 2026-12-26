/** Ejemplo 4. Coeficientes binomiales: de dos dimensiones a una. */
public class Ej04Binomial {
    static long llamadas = 0;

    static long binomialPuro(int n, int k) {
        llamadas++;
        if (k == 0 || k == n) return 1;
        return binomialPuro(n - 1, k - 1) + binomialPuro(n - 1, k);
    }

    static long binomial2D(int n, int k) {
        long[][] t = new long[n + 1][k + 1];
        for (int i = 0; i <= n; i++)
            for (int j = 0; j <= Math.min(i, k); j++)
                t[i][j] = (j == 0 || j == i) ? 1 : t[i - 1][j - 1] + t[i - 1][j];
        return t[n][k];
    }

    /** Una sola fila. El recorrido de j es descendente para no perder t[j-1]. */
    static long binomial1D(int n, int k, boolean traza) {
        long[] t = new long[k + 1];
        t[0] = 1;
        for (int i = 1; i <= n; i++) {
            for (int j = Math.min(i, k); j >= 1; j--) t[j] += t[j - 1];
            if (traza) {
                System.out.print("  i = " + i + ":");
                for (long x : t) System.out.printf("%4d", x);
                System.out.println();
            }
        }
        return t[k];
    }

    public static void main(String[] args) {
        final int n = 20, k = 10;
        System.out.println("Vector tras procesar cada fila, C(6,3):");
        System.out.println("Resultado: " + binomial1D(6, 3, true) + "\n");

        long r = binomialPuro(n, k);
        System.out.printf("C(%d,%d)%n", n, k);
        System.out.printf("Recursivo puro: %d  (llamadas: %d)%n", r, llamadas);
        System.out.printf("Tabla 2D      : %d  (celdas: %d)%n",
                          binomial2D(n, k), (n + 1) * (k + 1));
        System.out.printf("Vector 1D     : %d  (celdas: %d)%n",
                          binomial1D(n, k, false), k + 1);
    }
}
