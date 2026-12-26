/** Ejemplo 11. LCS en espacio lineal: algoritmo de Hirschberg. */
public class Ej11Hirschberg {
    static long celdas = 0;                 // celdas calculadas en total

    /** Última fila de la tabla LCS de x e y, calculada con un único vector. */
    static int[] ultimaFila(String x, String y) {
        int[] fila = new int[y.length() + 1];
        for (int i = 0; i < x.length(); i++) {
            int diagonal = 0;               // valor de (i-1, j-1)
            for (int j = 1; j <= y.length(); j++) {
                int arriba = fila[j];
                fila[j] = x.charAt(i) == y.charAt(j - 1)
                        ? diagonal + 1 : Math.max(arriba, fila[j - 1]);
                diagonal = arriba;
                celdas++;
            }
        }
        return fila;
    }

    static String invertir(String s) { return new StringBuilder(s).reverse().toString(); }

    /** Posición de y en la que conviene cortar al dividir x en x1 y x2. */
    static int mejorCorte(String x1, String x2, String y) {
        int[] izq = ultimaFila(x1, y);
        int[] der = ultimaFila(invertir(x2), invertir(y));
        int n = y.length(), corte = 0;
        for (int k = 1; k <= n; k++)
            if (izq[k] + der[n - k] > izq[corte] + der[n - corte]) corte = k;
        return corte;                       // izq y der dejan de estar referenciados
    }

    static String hirschberg(String x, String y) {
        if (x.isEmpty() || y.isEmpty()) return "";
        if (x.length() == 1) return y.contains(x) ? x : "";
        String x1 = x.substring(0, x.length() / 2), x2 = x.substring(x.length() / 2);
        int corte = mejorCorte(x1, x2, y);
        return hirschberg(x1, y.substring(0, corte)) + hirschberg(x2, y.substring(corte));
    }

    public static void main(String[] args) {
        String x = "ACCGGTCGAGTGCGCGGAAGCTTAGC";
        String y = "GTCGTTCGGAATGCCGTTGCTAAC";
        int m = x.length(), n = y.length();
        String s = hirschberg(x, y);
        long usadas = celdas;               // no se cuenta la comprobación

        System.out.printf("m = %d, n = %d%n", m, n);
        System.out.println("LCS     : " + s);
        System.out.printf("Longitud: %d (comprobada: %d)%n", s.length(), ultimaFila(x, y)[n]);
        System.out.printf("Celdas calculadas: %d (tabla completa: %d)%n", usadas, m * n);
        System.out.printf("Celdas en memoria: %d como maximo%n", 2 * (n + 1));
    }
}
