/** Ejemplo 18. Número de formas de pagar: combinaciones y secuencias. */
public class Ej18MonedasFormas {
    /** Moneda en el bucle exterior: 1+2 y 2+1 cuentan como una sola forma. */
    static long combinaciones(int[] monedas, int cantidad, boolean traza) {
        long[] f = new long[cantidad + 1];
        f[0] = 1;                                  // una forma: no usar monedas
        for (int d : monedas) {
            for (int c = d; c <= cantidad; c++) f[c] += f[c - d];
            if (traza) {
                System.out.printf("  hasta %2d:", d);
                for (long x : f) System.out.printf("%4d", x);
                System.out.println();
            }
        }
        return f[cantidad];
    }

    /** Cantidad en el bucle exterior: 1+2 y 2+1 cuentan como formas distintas. */
    static long secuencias(int[] monedas, int cantidad) {
        long[] f = new long[cantidad + 1];
        f[0] = 1;
        for (int c = 1; c <= cantidad; c++)
            for (int d : monedas)
                if (d <= c) f[c] += f[c - d];
        return f[cantidad];
    }

    public static void main(String[] args) {
        int[] m = {1, 2, 5};
        int[] euro = {1, 2, 5, 10, 20, 50, 100, 200};

        System.out.println("Monedas {1, 2, 5}, cantidad 10");
        System.out.println("Combinaciones: " + combinaciones(m, 10, true));
        System.out.println("Secuencias   : " + secuencias(m, 10));
        System.out.println("Formas de pagar 5 euros con monedas: "
                           + combinaciones(euro, 500, false));
    }
}
