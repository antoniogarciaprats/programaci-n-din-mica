/** Ejemplo 17. Cambio con el menor número de monedas. */
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Optional;
import java.util.OptionalInt;
import java.util.stream.Collectors;

public class Ej17MonedasMin {
    static final int IMPOSIBLE = Integer.MAX_VALUE;

    /** Monedas del cambio óptimo, o vacío si no existe. */
    static Optional<List<Integer>> cambio(int[] monedas, int cantidad) {
        int[] num = new int[cantidad + 1], ultima = new int[cantidad + 1];
        Arrays.fill(num, IMPOSIBLE);
        num[0] = 0;
        for (int c = 1; c <= cantidad; c++)
            for (int d : monedas)
                if (d <= c && num[c - d] != IMPOSIBLE && num[c - d] + 1 < num[c]) {
                    num[c] = num[c - d] + 1;
                    ultima[c] = d;
                }
        if (num[cantidad] == IMPOSIBLE) return Optional.empty();
        List<Integer> usadas = new ArrayList<>();
        for (int c = cantidad; c > 0; c -= ultima[c]) usadas.add(ultima[c]);
        return Optional.of(usadas);
    }

    /** Siempre la mayor moneda posible (monedas en orden ascendente). */
    static OptionalInt voraz(int[] monedas, int cantidad) {
        int total = 0;
        for (int i = monedas.length - 1; i >= 0; i--) {
            total += cantidad / monedas[i];
            cantidad %= monedas[i];
        }
        return cantidad == 0 ? OptionalInt.of(total) : OptionalInt.empty();
    }

    static void resolver(int[] monedas, int cantidad) {
        String lista = Arrays.stream(monedas).mapToObj(Integer::toString)
                             .collect(Collectors.joining(", ", "{", "}"));
        System.out.println("Monedas " + lista + ", cantidad " + cantidad);

        OptionalInt v = voraz(monedas, cantidad);
        System.out.println("  Voraz   : "
            + (v.isPresent() ? v.getAsInt() + " monedas" : "no encuentra cambio"));
        System.out.println("  Dinamica: " + cambio(monedas, cantidad)
            .map(u -> u.size() + " monedas: " + u.stream().map(String::valueOf)
                                                 .collect(Collectors.joining(" ")))
            .orElse("imposible"));
    }

    public static void main(String[] args) {
        resolver(new int[] {1, 7, 10}, 14);
        resolver(new int[] {4, 6, 9}, 12);
        resolver(new int[] {4, 6, 9}, 11);
        resolver(new int[] {1, 2, 5, 10, 20, 50}, 88);
    }
}
