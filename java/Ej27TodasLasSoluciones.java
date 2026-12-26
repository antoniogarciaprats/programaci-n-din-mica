/** Ejemplo 27. Todas las soluciones óptimas de una mochila 0/1. */
import java.util.ArrayDeque;
import java.util.Arrays;
import java.util.Deque;

public class Ej27TodasLasSoluciones {
    static final String[] NOMBRE = {"A", "B", "C", "D", "E", "F"};
    static final int[] PESO  = {4, 3, 5, 2, 6, 1};
    static final int[] VALOR = {9, 7, 12, 4, 13, 2};
    static final int N = PESO.length, CAP = 10;

    static final int[][] v = new int[N + 1][CAP + 1];         // valor óptimo
    static final long[][] num = new long[N + 1][CAP + 1];     // selecciones óptimas

    static void rellenar() {
        Arrays.fill(num[0], 1);                               // la selección vacía
        for (int i = 1; i <= N; i++)
            for (int w = 0; w <= CAP; w++) {
                int p = PESO[i - 1];
                int sin = v[i - 1][w];
                int con = p <= w ? v[i - 1][w - p] + VALOR[i - 1] : -1;
                v[i][w] = Math.max(sin, con);
                if (sin == v[i][w]) num[i][w] += num[i - 1][w];
                if (con == v[i][w]) num[i][w] += num[i - 1][w - p];
            }
    }

    /** Vuelta atrás guiada por la tabla: solo sigue las decisiones óptimas. */
    static void enumerar(int i, int w, Deque<String> elegidos) {
        if (i == 0) {
            System.out.println("  {" + String.join(", ", elegidos) + "}");
            return;
        }
        int p = PESO[i - 1];
        if (v[i][w] == v[i - 1][w]) enumerar(i - 1, w, elegidos);
        if (p <= w && v[i][w] == v[i - 1][w - p] + VALOR[i - 1]) {
            elegidos.push(NOMBRE[i - 1]);
            enumerar(i - 1, w - p, elegidos);
            elegidos.pop();
        }
    }

    public static void main(String[] args) {
        rellenar();
        System.out.println("Valor total: " + v[N][CAP]);
        System.out.println("Selecciones que lo alcanzan: " + num[N][CAP]);
        enumerar(N, CAP, new ArrayDeque<>());
    }
}
