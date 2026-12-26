/** Ejemplo 22. Floyd-Warshall con detección de ciclos negativos. */
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public class Ej22FloydNegativos {
    static final int INF = 1_000_000_000, MENOS_INF = Integer.MIN_VALUE;

    record Arco(int u, int v, int w) { }

    static int[][] distancias(int n, List<Arco> arcos) {
        int[][] d = new int[n][n];
        for (int i = 0; i < n; i++) {
            Arrays.fill(d[i], INF);
            d[i][i] = 0;
        }
        for (Arco a : arcos) d[a.u()][a.v()] = a.w();
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (d[i][k] != INF && d[k][j] != INF && d[i][k] + d[k][j] < d[i][j])
                        d[i][j] = d[i][k] + d[k][j];
        return d;
    }

    public static void main(String[] args) {
        final int n = 6;
        int[][] d = distancias(n, List.of(
            new Arco(0, 1, 4), new Arco(1, 2, 1), new Arco(2, 3, -5), new Arco(3, 1, 2),
            new Arco(3, 4, 6), new Arco(5, 0, 3), new Arco(5, 4, 7)));

        // Un valor negativo en la diagonal revela un ciclo negativo.
        List<Integer> enCiclo = new ArrayList<>();
        for (int k = 0; k < n; k++) if (d[k][k] < 0) enCiclo.add(k);
        StringBuilder sb = new StringBuilder("Nodos en ciclos negativos:");
        for (int k : enCiclo) sb.append(' ').append(k);
        System.out.println(sb);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int x = d[i][j];
                // i -> t -> j con t en un ciclo negativo: distancia no acotada.
                for (int t : enCiclo)
                    if (d[i][t] != INF && d[t][j] != INF) x = MENOS_INF;
                System.out.printf("%6s", x == MENOS_INF ? "-INF" : x == INF ? "INF" : "" + x);
            }
            System.out.println();
        }
    }
}
