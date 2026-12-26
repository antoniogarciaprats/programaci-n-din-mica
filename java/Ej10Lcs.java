/** Ejemplo 10. Subsecuencia común más larga (LCS) con tabla y reconstrucción. */
public class Ej10Lcs {
    static int[][] lcsTabla(String x, String y) {
        int[][] t = new int[x.length() + 1][y.length() + 1];
        for (int i = 1; i <= x.length(); i++)
            for (int j = 1; j <= y.length(); j++)
                t[i][j] = x.charAt(i - 1) == y.charAt(j - 1)
                        ? t[i - 1][j - 1] + 1
                        : Math.max(t[i - 1][j], t[i][j - 1]);
        return t;
    }

    /** Recorre la tabla desde la esquina final y recoge los caracteres comunes. */
    static String lcsReconstruir(int[][] t, String x, String y) {
        StringBuilder sb = new StringBuilder();
        int i = x.length(), j = y.length();
        while (t[i][j] > 0) {
            if (x.charAt(i - 1) == y.charAt(j - 1)) {
                sb.append(x.charAt(i - 1));
                i--; j--;
            } else if (t[i - 1][j] >= t[i][j - 1]) {
                i--;
            } else {
                j--;
            }
        }
        return sb.reverse().toString();
    }

    public static void main(String[] args) {
        String x = "PROGRAMAR", y = "ORGANIGRAMA";
        int[][] t = lcsTabla(x, y);

        System.out.print("       ");
        for (char c : y.toCharArray()) System.out.printf("%3c", c);
        System.out.println();
        for (int i = 0; i < t.length; i++) {
            System.out.printf("%3c ", i == 0 ? ' ' : x.charAt(i - 1));
            for (int v : t[i]) System.out.printf("%3d", v);
            System.out.println();
        }
        System.out.println("Longitud: " + t[x.length()][y.length()]);
        System.out.println("LCS     : " + lcsReconstruir(t, x, y));
    }
}
