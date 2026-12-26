/** Ejemplo 2. Camino de coste mínimo en una cuadrícula (derecha o abajo). */
import java.util.ArrayDeque;
import java.util.Deque;

public class Ej02Cuadricula {
    static final int[][] COSTE = {
        {3, 1, 4, 2, 8},
        {2, 9, 1, 3, 1},
        {5, 2, 7, 1, 6},
        {4, 3, 2, 5, 1}
    };
    static final int F = COSTE.length, C = COSTE[0].length;

    /** Descendente: mínimo coste de (0,0) a (i,j). memo = 0 señala lo pendiente. */
    static int minimoMemo(int i, int j, int[][] memo) {
        if (i == 0 && j == 0) return COSTE[0][0];
        if (memo[i][j] != 0) return memo[i][j];
        int mejor;
        if (i == 0)      mejor = minimoMemo(0, j - 1, memo);
        else if (j == 0) mejor = minimoMemo(i - 1, 0, memo);
        else             mejor = Math.min(minimoMemo(i - 1, j, memo),
                                          minimoMemo(i, j - 1, memo));
        return memo[i][j] = mejor + COSTE[i][j];
    }

    /** Ascendente: rellena d y dir (decisión: 'A' arriba, 'I' izquierda). */
    static void minimoTabla(int[][] d, char[][] dir) {
        for (int i = 0; i < F; i++)
            for (int j = 0; j < C; j++) {
                if (i == 0 && j == 0) {
                    d[i][j] = COSTE[i][j];
                    dir[i][j] = '*';
                } else if (j == 0 || (i > 0 && d[i - 1][j] <= d[i][j - 1])) {
                    d[i][j] = d[i - 1][j] + COSTE[i][j];
                    dir[i][j] = 'A';
                } else {
                    d[i][j] = d[i][j - 1] + COSTE[i][j];
                    dir[i][j] = 'I';
                }
            }
    }

    public static void main(String[] args) {
        int[][] d = new int[F][C];
        char[][] dir = new char[F][C];
        minimoTabla(d, dir);

        System.out.println("Tabla de costes acumulados:");
        for (int[] fila : d) {
            for (int v : fila) System.out.printf("%4d", v);
            System.out.println();
        }
        int memo = minimoMemo(F - 1, C - 1, new int[F][C]);
        System.out.println("Coste (descendente): " + memo);
        System.out.println("Coste (ascendente) : " + d[F - 1][C - 1]);

        Deque<String> camino = new ArrayDeque<>();
        int i = F - 1, j = C - 1;
        while (true) {
            camino.addFirst("(" + i + "," + j + ")");     // invierte el recorrido
            if (dir[i][j] == '*') break;
            if (dir[i][j] == 'A') i--; else j--;
        }
        System.out.println("Camino: " + String.join(" ", camino));
    }
}
