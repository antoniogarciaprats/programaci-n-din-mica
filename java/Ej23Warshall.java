/** Ejemplo 23. Cierre transitivo: Warshall clásico y con filas de bits. */
import java.util.BitSet;

public class Ej23Warshall {
    static final String[] MODULO = {"app", "web", "api", "datos", "log", "pruebas"};
    static final int[][] ARCOS = {          // {a, b}: el módulo a depende de b
        {0, 1}, {0, 2}, {1, 2}, {2, 3}, {3, 4}, {5, 0}
    };

    static void warshall(boolean[][] r) {
        int n = r.length;
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    r[i][j] |= r[i][k] && r[k][j];
    }

    /** Cada fila es un BitSet: la unión se hace por palabras de 64 bits. */
    static void warshallBits(BitSet[] fila) {
        for (int k = 0; k < fila.length; k++)
            for (BitSet f : fila)
                if (f.get(k)) f.or(fila[k]);
    }

    public static void main(String[] args) {
        int n = MODULO.length;
        boolean[][] r = new boolean[n][n];
        BitSet[] fila = new BitSet[n];
        for (int i = 0; i < n; i++) fila[i] = new BitSet(n);
        for (int[] a : ARCOS) {
            r[a[0]][a[1]] = true;
            fila[a[0]].set(a[1]);
        }
        warshall(r);
        warshallBits(fila);

        boolean iguales = true;
        for (int i = 0; i < n; i++) {
            StringBuilder sb = new StringBuilder(String.format("%-8s", MODULO[i]));
            for (int j = 0; j < n; j++) {
                sb.append(r[i][j] ? " 1" : " 0");
                iguales &= r[i][j] == fila[i].get(j);
            }
            sb.append("   depende de:");
            fila[i].stream().forEach(j -> sb.append(' ').append(MODULO[j]));
            System.out.println(sb);
        }
        System.out.println("Las dos versiones coinciden: " + (iguales ? "si" : "no"));
    }
}
