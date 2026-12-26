/** Ejemplo 26. Arbitraje de divisas como búsqueda de un ciclo negativo. */
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.Locale;

public class Ej26Arbitraje {
    static final String[] DIVISA = {"EUR", "USD", "GBP", "CHF"};
    /** TASA[i][j]: unidades de j que se obtienen por una de i (datos ficticios). */
    static final double[][] TASA = {
        {1.0000, 1.1000, 0.8500, 0.9600},
        {0.9050, 1.0000, 0.7750, 0.8700},
        {1.1700, 1.2850, 1.0000, 1.1450},
        {1.0350, 1.1400, 0.8650, 1.0000}
    };
    static final double EPS = 1e-12;

    static List<Integer> buscar(double[][] tasa) {
        int n = tasa.length, x = -1;
        double[] d = new double[n];
        int[] pred = new int[n];
        Arrays.fill(pred, -1);
        for (int pasada = 0; pasada < n; pasada++) {
            x = -1;
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++) {
                    double w = -Math.log(tasa[u][v]);     // producto > 1 <=> suma < 0
                    if (u != v && d[u] + w < d[v] - EPS) {
                        d[v] = d[u] + w;
                        pred[v] = u;
                        x = v;
                    }
                }
        }
        if (x == -1) return List.of();
        for (int i = 0; i < n; i++) x = pred[x];
        List<Integer> ciclo = new ArrayList<>(List.of(x));
        for (int v = pred[x]; v != x; v = pred[v]) ciclo.add(v);
        Collections.reverse(ciclo);
        Collections.rotate(ciclo, -ciclo.indexOf(Collections.min(ciclo)));
        return ciclo;
    }

    public static void main(String[] args) {
        Locale.setDefault(Locale.ROOT);                   // punto como separador decimal
        List<Integer> ciclo = buscar(TASA);
        if (ciclo.isEmpty()) {
            System.out.println("No hay oportunidad de arbitraje");
            return;
        }
        double importe = 1000.0;
        System.out.printf("Inicio: %.2f %s%n", importe, DIVISA[ciclo.get(0)]);
        for (int i = 0; i < ciclo.size(); i++) {
            int a = ciclo.get(i), b = ciclo.get((i + 1) % ciclo.size());
            importe *= TASA[a][b];
            System.out.printf("  %s -> %s a %.4f: %.2f %s%n",
                              DIVISA[a], DIVISA[b], TASA[a][b], importe, DIVISA[b]);
        }
        System.out.printf("Ganancia: %.3f %%%n", (importe / 1000.0 - 1.0) * 100.0);
    }
}
