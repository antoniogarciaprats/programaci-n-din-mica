/** Ejemplo 16. Cadena de matrices: recursión pura frente a memorización. */
public class Ej16MatricesMemo {
    private final int[] p;
    private final long[][] memo;          // 0 = sin calcular (todo coste es > 0)
    long llamadas = 0;

    Ej16MatricesMemo(int[] p) {
        this.p = p;
        this.memo = new long[p.length][p.length];
    }

    private long producto(int i, int k, int j) { return (long) p[i - 1] * p[k] * p[j]; }

    long puro(int i, int j) {
        llamadas++;
        if (i == j) return 0;
        long mejor = Long.MAX_VALUE;
        for (int k = i; k < j; k++)
            mejor = Math.min(mejor, puro(i, k) + puro(k + 1, j) + producto(i, k, j));
        return mejor;
    }

    long conMemo(int i, int j) {
        llamadas++;
        if (i == j) return 0;
        if (memo[i][j] != 0) return memo[i][j];
        long mejor = Long.MAX_VALUE;
        for (int k = i; k < j; k++)
            mejor = Math.min(mejor, conMemo(i, k) + conMemo(k + 1, j) + producto(i, k, j));
        return memo[i][j] = mejor;
    }

    public static void main(String[] args) {
        System.out.printf("%3s %8s %15s %15s%n",
                          "n", "coste", "llamadas puras", "llamadas memo");
        for (int n = 2; n <= 12; n += 2) {
            int[] p = new int[n + 1];
            for (int i = 0; i <= n; i++) p[i] = 5 + (i * 7) % 13;
            Ej16MatricesMemo a = new Ej16MatricesMemo(p), b = new Ej16MatricesMemo(p);
            long coste = a.puro(1, n);
            if (b.conMemo(1, n) != coste) throw new IllegalStateException("Discrepancia");
            System.out.printf("%3d %8d %15d %15d%n", n, coste, a.llamadas, b.llamadas);
        }
    }
}
