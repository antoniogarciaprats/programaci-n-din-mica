/** Ejemplo 12. Comparador de textos por líneas basado en la LCS. */
import java.util.List;

public class Ej12MiniDiff {
    /** t[i][j]: longitud de la LCS de los sufijos a[i..] y b[j..]. */
    static int[][] tablaSufijos(List<String> a, List<String> b) {
        int[][] t = new int[a.size() + 1][b.size() + 1];
        for (int i = a.size() - 1; i >= 0; i--)
            for (int j = b.size() - 1; j >= 0; j--)
                t[i][j] = a.get(i).equals(b.get(j))
                        ? t[i + 1][j + 1] + 1
                        : Math.max(t[i + 1][j], t[i][j + 1]);
        return t;
    }

    public static void main(String[] args) {
        List<String> antes = """
            servidor = produccion
            puerto = 8080
            cache = no
            hilos = 4
            registro = basico
            idioma = es""".lines().toList();
        List<String> despues = """
            servidor = produccion
            puerto = 8443
            tls = si
            hilos = 4
            registro = completo
            idioma = es
            zona = Europe/Madrid""".lines().toList();

        int[][] t = tablaSufijos(antes, despues);
        int m = antes.size(), n = despues.size();
        int i = 0, j = 0, borradas = 0, nuevas = 0;
        while (i < m || j < n) {
            if (i < m && j < n && antes.get(i).equals(despues.get(j))) {
                System.out.println("  " + antes.get(i));
                i++; j++;
            } else if (j == n || (i < m && t[i + 1][j] >= t[i][j + 1])) {
                System.out.println("- " + antes.get(i++));
                borradas++;
            } else {
                System.out.println("+ " + despues.get(j++));
                nuevas++;
            }
        }
        System.out.printf("Comunes: %d, borradas: %d, nuevas: %d%n",
                          t[0][0], borradas, nuevas);
    }
}
