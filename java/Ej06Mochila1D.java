/** Ejemplo 6. Mochila 0/1 con un vector: importancia del sentido del recorrido. */
public class Ej06Mochila1D {
    static final int CAP = 10;
    static final int[] PESO  = {4, 3, 5, 2, 6};
    static final int[] VALOR = {9, 7, 12, 3, 14};

    static void mostrar(int[] v) {
        for (int x : v) System.out.printf("%4d", x);
        System.out.println();
    }

    /** Correcto: capacidades en orden descendente. */
    static int mochilaDescendente() {
        int[] v = new int[CAP + 1];
        for (int i = 0; i < PESO.length; i++) {
            for (int w = CAP; w >= PESO[i]; w--)
                v[w] = Math.max(v[w], v[w - PESO[i]] + VALOR[i]);
            mostrar(v);
        }
        return v[CAP];
    }

    /** Incorrecto para 0/1: reutiliza el objeto recién añadido. */
    static int mochilaAscendente() {
        int[] v = new int[CAP + 1];
        for (int i = 0; i < PESO.length; i++) {
            for (int w = PESO[i]; w <= CAP; w++)
                v[w] = Math.max(v[w], v[w - PESO[i]] + VALOR[i]);
            mostrar(v);
        }
        return v[CAP];
    }

    public static void main(String[] args) {
        System.out.println("Recorrido descendente (mochila 0/1):");
        int bien = mochilaDescendente();
        System.out.println("Recorrido ascendente (repite objetos):");
        int mal = mochilaAscendente();
        System.out.println("Resultado descendente: " + bien);
        System.out.println("Resultado ascendente : " + mal);
    }
}
