/** Ejemplo 24. Bellman-Ford con parada anticipada y reconstrucción de caminos. */
import java.util.Arrays;
import java.util.List;
import java.util.Optional;

public class Ej24BellmanFord {
    static final int INF = 1_000_000_000;

    record Arco(int u, int v, int w) { }
    record Resultado(int[] d, int[] pred) { }

    /** Vacío si hay un ciclo negativo alcanzable desde el origen. */
    static Optional<Resultado> bellmanFord(int n, List<Arco> arcos, int origen) {
        int[] d = new int[n], pred = new int[n];
        Arrays.fill(d, INF);
        Arrays.fill(pred, -1);
        d[origen] = 0;
        for (int pasada = 1; pasada <= n; pasada++) {
            boolean cambio = false;
            for (Arco a : arcos)
                if (d[a.u()] != INF && d[a.u()] + a.w() < d[a.v()]) {
                    d[a.v()] = d[a.u()] + a.w();
                    pred[a.v()] = a.u();
                    cambio = true;
                }
            System.out.print("Pasada " + pasada + ":");
            if (!cambio) {
                System.out.println(" sin cambios, fin");
                return Optional.of(new Resultado(d, pred));
            }
            for (int x : d) System.out.printf("%5s", x == INF ? "INF" : "" + x);
            System.out.println();
        }
        return Optional.empty();                    // la pasada n aún mejoró algo
    }

    static String camino(int[] pred, int v) {
        return pred[v] == -1 ? "" + v : camino(pred, pred[v]) + " -> " + v;
    }

    public static void main(String[] args) {
        final int n = 6;
        List<Arco> arcos = List.of(
            new Arco(4, 5, 2), new Arco(3, 4, 1), new Arco(1, 3, 3), new Arco(2, 1, -4),
            new Arco(0, 1, 7), new Arco(0, 2, 6), new Arco(2, 4, 9), new Arco(1, 4, 5),
            new Arco(3, 5, 8));
        Optional<Resultado> r = bellmanFord(n, arcos, 0);
        if (r.isEmpty()) {
            System.out.println("Existe un ciclo negativo alcanzable");
            System.exit(1);
        }
        for (int v = 0; v < n; v++)
            System.out.printf("Hasta %d: coste %3d, camino %s%n",
                              v, r.get().d()[v], camino(r.get().pred(), v));
    }
}
