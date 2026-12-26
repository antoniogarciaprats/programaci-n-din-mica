/** Ejemplo 15. Multiplicación encadenada de matrices: tabla y parentización. */
public class Ej15Matrices {
    /** m[i][j]: coste mínimo de A_i...A_j; s[i][j]: posición del último producto. */
    record Plan(long[][] m, int[][] s) { }

    static Plan ordenOptimo(int[] p) {
        int n = p.length - 1;
        long[][] m = new long[n + 1][n + 1];
        int[][] s = new int[n + 1][n + 1];
        for (int largo = 2; largo <= n; largo++)
            for (int i = 1; i + largo - 1 <= n; i++) {
                int j = i + largo - 1;
                m[i][j] = Long.MAX_VALUE;
                for (int k = i; k < j; k++) {
                    long c = m[i][k] + m[k + 1][j] + (long) p[i - 1] * p[k] * p[j];
                    if (c < m[i][j]) { m[i][j] = c; s[i][j] = k; }
                }
            }
        return new Plan(m, s);
    }

    static String parentizar(int[][] s, int i, int j) {
        if (i == j) return "A" + i;
        int k = s[i][j];
        return "(" + parentizar(s, i, k) + " x " + parentizar(s, k + 1, j) + ")";
    }

    public static void main(String[] args) {
        int[] p = {10, 40, 20, 25, 5, 30};              // A_i: p[i-1] x p[i]
        int n = p.length - 1;
        Plan plan = ordenOptimo(p);

        System.out.println("Costes m[i][j]:");
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++)
                System.out.printf("%8s", j < i ? "." : Long.toString(plan.m()[i][j]));
            System.out.println();
        }
        long izquierda = 0;                             // de izquierda a derecha
        for (int j = 2; j <= n; j++) izquierda += (long) p[0] * p[j - 1] * p[j];

        System.out.println("Orden optimo       : " + parentizar(plan.s(), 1, n));
        System.out.println("Coste optimo       : " + plan.m()[1][n]);
        System.out.println("De izquierda a der.: " + izquierda);
    }
}
