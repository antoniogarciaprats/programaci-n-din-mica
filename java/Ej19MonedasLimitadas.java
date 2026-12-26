/** Ejemplo 19. Cambio con existencias limitadas de cada moneda. */
import java.util.Arrays;

public class Ej19MonedasLimitadas {
    static final int INF = 1_000_000;

    record Tipo(int valor, int existencias) { }

    private final Tipo[] tipos;
    private final int[][] num;     // num[i][c]: mínimo de piezas con los i primeros tipos
    private final int[][] uso;     // uso[i][c]: unidades del tipo i en esa solución

    Ej19MonedasLimitadas(Tipo[] tipos, int maximo) {
        this.tipos = tipos;
        num = new int[tipos.length + 1][maximo + 1];
        uso = new int[tipos.length + 1][maximo + 1];
        for (int[] fila : num) Arrays.fill(fila, INF);
        num[0][0] = 0;
        for (int i = 1; i <= tipos.length; i++) {
            int d = tipos[i - 1].valor(), hay = tipos[i - 1].existencias();
            for (int c = 0; c <= maximo; c++)
                for (int u = 0; u <= hay && u * d <= c; u++) {
                    int total = num[i - 1][c - u * d] + u;
                    if (total < num[i][c]) {
                        num[i][c] = total;
                        uso[i][c] = u;
                    }
                }
        }
    }

    String cambio(int c) {
        int n = tipos.length;
        if (num[n][c] >= INF) return "no hay cambio posible";
        StringBuilder sb = new StringBuilder(num[n][c] + " piezas =");
        for (int i = n; i > 0; i--) {
            int u = uso[i][c], d = tipos[i - 1].valor();
            if (u > 0) sb.append(' ').append(u).append('x').append(d);
            c -= u * d;
        }
        return sb.toString();
    }

    public static void main(String[] args) {
        Tipo[] tipos = {
            new Tipo(50, 1), new Tipo(20, 4), new Tipo(10, 0), new Tipo(5, 1), new Tipo(2, 5)
        };
        Ej19MonedasLimitadas caja = new Ej19MonedasLimitadas(tipos, 200);
        for (int c : new int[] {60, 77, 83, 3, 145})
            System.out.printf("%3d: %s%n", c, caja.cambio(c));
    }
}
