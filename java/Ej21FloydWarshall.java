/** Ejemplo 21. Floyd-Warshall con reconstrucción de caminos. */
import java.util.StringJoiner;

public class Ej21FloydWarshall {
    static final int INF = 1_000_000_000;

    private final int[][] d;       // distancias mínimas
    private final int[][] sig;     // primer nodo tras i en el camino hacia j

    Ej21FloydWarshall(int[][] pesos) {
        int n = pesos.length;
        d = new int[n][];
        sig = new int[n][n];
        for (int i = 0; i < n; i++) {
            d[i] = pesos[i].clone();                    // no altera la entrada
            for (int j = 0; j < n; j++) sig[i][j] = d[i][j] < INF ? j : -1;
        }
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++) {
                if (d[i][k] == INF) continue;
                for (int j = 0; j < n; j++)
                    if (d[k][j] != INF && d[i][k] + d[k][j] < d[i][j]) {
                        d[i][j] = d[i][k] + d[k][j];
                        sig[i][j] = sig[i][k];
                    }
            }
    }

    String camino(int i, int j) {
        if (sig[i][j] == -1) return "sin camino";
        StringJoiner nodos = new StringJoiner(" -> ").add("" + i);
        while (i != j) {
            i = sig[i][j];
            nodos.add("" + i);
        }
        return nodos.toString();
    }

    static void mostrar(String titulo, int[][] a) {
        System.out.println(titulo);
        for (int[] fila : a) {
            for (int x : fila) System.out.printf("%5s", x == INF ? "INF" : "" + x);
            System.out.println();
        }
    }

    public static void main(String[] args) {
        int[][] pesos = {
            {  0,   6, INF,   2, INF},
            {INF,   0,   3, INF, INF},
            {INF, INF,   0, INF,   4},
            {INF,   3,   9,   0,  12},
            {  5, INF,  -2, INF,   0}
        };
        Ej21FloydWarshall r = new Ej21FloydWarshall(pesos);
        mostrar("Matriz de pesos:", pesos);
        mostrar("Distancias minimas:", r.d);
        mostrar("Siguiente nodo:", r.sig);
        for (int[] q : new int[][] {{0, 2}, {3, 0}, {2, 1}})
            System.out.printf("%d -> %d (coste %d): %s%n",
                              q[0], q[1], r.d[q[0]][q[1]], r.camino(q[0], q[1]));
    }
}
