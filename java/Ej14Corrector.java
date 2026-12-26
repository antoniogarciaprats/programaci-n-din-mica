/** Ejemplo 14. Corrector: distancia de edición en dos filas con umbral. */
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.OptionalInt;

public class Ej14Corrector {
    record Sugerencia(String palabra, int d) { }

    static final List<String> DICCIONARIO = List.of(
        "algoritmo", "logaritmo", "ritmo", "matriz", "matraz", "memoria",
        "mochila", "moneda", "grafo", "camino", "tabla", "estado");
    static final int UMBRAL = 2;

    /** Distancia de Levenshtein; resultado vacío si se supera el límite. */
    static OptionalInt distancia(String x, String y, int limite) {
        int m = x.length(), n = y.length();
        if (Math.abs(m - n) > limite) return OptionalInt.empty();
        int[] previa = new int[n + 1], actual = new int[n + 1];
        for (int j = 0; j <= n; j++) previa[j] = j;
        for (int i = 1; i <= m; i++) {
            int menor = actual[0] = i;
            for (int j = 1; j <= n; j++) {
                int sustituir = x.charAt(i - 1) == y.charAt(j - 1) ? 0 : 1;
                actual[j] = Math.min(previa[j - 1] + sustituir,
                                     Math.min(previa[j], actual[j - 1]) + 1);
                menor = Math.min(menor, actual[j]);
            }
            if (menor > limite) return OptionalInt.empty();     // ya no puede mejorar
            int[] aux = previa; previa = actual; actual = aux;
        }
        return previa[n] <= limite ? OptionalInt.of(previa[n]) : OptionalInt.empty();
    }

    public static void main(String[] args) {
        for (String q : List.of("algortimo", "matris", "mocila", "grafico", "zzz")) {
            List<Sugerencia> lista = new ArrayList<>();
            for (String p : DICCIONARIO)
                distancia(q, p, UMBRAL).ifPresent(d -> lista.add(new Sugerencia(p, d)));
            lista.sort(Comparator.comparingInt(Sugerencia::d)
                                 .thenComparing(Sugerencia::palabra));

            StringBuilder sb = new StringBuilder(q + " ->");
            if (lista.isEmpty()) sb.append(" sin sugerencias");
            for (Sugerencia s : lista)
                sb.append(' ').append(s.palabra()).append('(').append(s.d()).append(')');
            System.out.println(sb);
        }
    }
}
