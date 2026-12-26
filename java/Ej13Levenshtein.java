/** Ejemplo 13. Distancia de edición y secuencia de operaciones. */
import java.util.ArrayDeque;
import java.util.Deque;

public class Ej13Levenshtein {
    static int[][] distancia(String x, String y) {
        int m = x.length(), n = y.length();
        int[][] d = new int[m + 1][n + 1];
        for (int i = 0; i <= m; i++) d[i][0] = i;         // borrar i caracteres
        for (int j = 0; j <= n; j++) d[0][j] = j;         // insertar j caracteres
        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++) {
                int sustituir = x.charAt(i - 1) == y.charAt(j - 1) ? 0 : 1;
                d[i][j] = Math.min(d[i - 1][j - 1] + sustituir,
                                   Math.min(d[i - 1][j], d[i][j - 1]) + 1);
            }
        return d;
    }

    /** Reconstruye las operaciones desde el final; la pila las deja en orden. */
    static Deque<String> operaciones(String x, String y, int[][] d) {
        Deque<String> ops = new ArrayDeque<>();
        int i = x.length(), j = y.length();
        while (i > 0 || j > 0) {
            boolean igual = i > 0 && j > 0 && x.charAt(i - 1) == y.charAt(j - 1);
            if (i > 0 && j > 0 && d[i][j] == d[i - 1][j - 1] + (igual ? 0 : 1)) {
                i--; j--;
                ops.push(igual ? "conservar  " + x.charAt(i)
                               : "sustituir  " + x.charAt(i) + " por " + y.charAt(j));
            } else if (i > 0 && d[i][j] == d[i - 1][j] + 1) {
                ops.push("borrar     " + x.charAt(--i));
            } else {
                ops.push("insertar   " + y.charAt(--j));
            }
        }
        return ops;
    }

    public static void main(String[] args) {
        String x = "CARTERO", y = "CUADERNO";
        int[][] d = distancia(x, y);

        System.out.print("       ");
        for (char c : y.toCharArray()) System.out.printf("%3c", c);
        System.out.println();
        for (int i = 0; i < d.length; i++) {
            System.out.printf("%3c ", i == 0 ? ' ' : x.charAt(i - 1));
            for (int v : d[i]) System.out.printf("%3d", v);
            System.out.println();
        }
        System.out.println("Distancia: " + d[x.length()][y.length()]);
        for (String op : operaciones(x, y, d)) System.out.println("  " + op);
    }
}
