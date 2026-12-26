/** Ejemplo 25. Extracción de un ciclo negativo con Bellman-Ford. */
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;

public class Ej25CicloNegativo {
    /**
     * Nodos de un ciclo negativo (lista vacía si no hay). Cada arco es {u, v, peso}.
     * Empezar con d = 0 equivale a añadir un origen ficticio unido a todos los nodos.
     */
    static List<Integer> cicloNegativo(int[][] arcos, int n) {
        int[] d = new int[n], pred = new int[n];
        Arrays.fill(pred, -1);
        int x = -1;
        for (int pasada = 0; pasada < n; pasada++) {
            x = -1;
            for (int[] a : arcos)
                if (d[a[0]] + a[2] < d[a[1]]) {
                    d[a[1]] = d[a[0]] + a[2];
                    pred[a[1]] = a[0];
                    x = a[1];
                }
            if (x == -1) return List.of();            // estabilizado: no hay ciclo
        }
        for (int i = 0; i < n; i++) x = pred[x];      // garantiza estar en el ciclo

        List<Integer> ciclo = new ArrayList<>(List.of(x));
        for (int v = pred[x]; v != x; v = pred[v]) ciclo.add(v);
        Collections.reverse(ciclo);                   // sentido de los arcos
        Collections.rotate(ciclo, -ciclo.indexOf(Collections.min(ciclo)));
        return ciclo;
    }

    static int peso(int[][] arcos, int u, int v) {
        for (int[] a : arcos) if (a[0] == u && a[1] == v) return a[2];
        throw new IllegalArgumentException("No existe el arco " + u + " -> " + v);
    }

    static void analizar(String nombre, int[][] arcos, int n) {
        List<Integer> ciclo = cicloNegativo(arcos, n);
        if (ciclo.isEmpty()) {
            System.out.println(nombre + ": sin ciclos negativos");
            return;
        }
        int total = 0;
        StringBuilder sb = new StringBuilder(nombre + ": " + ciclo.get(0));
        for (int i = 0; i < ciclo.size(); i++) {
            int u = ciclo.get(i), v = ciclo.get((i + 1) % ciclo.size());
            total += peso(arcos, u, v);
            sb.append(" -> ").append(v);
        }
        System.out.println(sb + "  (peso " + total + ")");
    }

    public static void main(String[] args) {
        analizar("Grafo 1", new int[][] {{0,1,3}, {1,2,4}, {2,3,-6}, {3,4,1},
                                         {4,2,2}, {3,1,1}, {4,5,5}}, 6);
        analizar("Grafo 2", new int[][] {{0,1,3}, {1,2,4}, {2,3,-6}, {3,4,1},
                                         {4,2,6}, {3,1,3}, {4,5,5}}, 6);
    }
}
