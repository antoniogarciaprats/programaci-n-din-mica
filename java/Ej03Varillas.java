/** Ejemplo 3. Corte de varillas: ingreso máximo y lista de cortes. */
import java.util.Arrays;
import java.util.stream.IntStream;

public class Ej03Varillas {
    /** PRECIO[k] = precio de venta de una pieza de longitud k. */
    static final int[] PRECIO = {0, 2, 4, 9, 13, 14, 17, 20, 24};

    record Plan(int[] ingreso, int[] corte) { }

    static int mayorPieza(int n) { return Math.min(n, PRECIO.length - 1); }

    /** Descendente. memo[n] == -1 indica un subproblema aún sin resolver. */
    static int ingresoMemo(int n, int[] memo) {
        if (n == 0) return 0;
        if (memo[n] >= 0) return memo[n];
        int mejor = 0;
        for (int k = 1; k <= mayorPieza(n); k++)
            mejor = Math.max(mejor, PRECIO[k] + ingresoMemo(n - k, memo));
        return memo[n] = mejor;
    }

    /** Ascendente. corte[j]: longitud de la primera pieza de una varilla de j. */
    static Plan ingresoTabla(int n) {
        int[] ingreso = new int[n + 1], corte = new int[n + 1];
        for (int j = 1; j <= n; j++)
            for (int k = 1; k <= mayorPieza(j); k++)
                if (PRECIO[k] + ingreso[j - k] > ingreso[j]) {
                    ingreso[j] = PRECIO[k] + ingreso[j - k];
                    corte[j] = k;
                }
        return new Plan(ingreso, corte);
    }

    static void mostrar(String etiqueta, int[] v) {
        StringBuilder sb = new StringBuilder(etiqueta);
        for (int x : v) sb.append(String.format("%4d", x));
        System.out.println(sb);
    }

    public static void main(String[] args) {
        final int n = 10;
        int[] memo = new int[n + 1];
        Arrays.fill(memo, -1);
        Plan p = ingresoTabla(n);

        mostrar("longitud: ", IntStream.rangeClosed(0, n).toArray());
        mostrar("ingreso : ", p.ingreso());
        mostrar("corte   : ", p.corte());
        System.out.println("Ingreso (descendente): " + ingresoMemo(n, memo));
        System.out.println("Ingreso (ascendente) : " + p.ingreso()[n]);
        System.out.print("Piezas:");
        for (int r = n; r > 0; r -= p.corte()[r]) System.out.print(" " + p.corte()[r]);
        System.out.println();
    }
}
