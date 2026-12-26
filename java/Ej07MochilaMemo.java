/** Ejemplo 7. Mochila 0/1 descendente: solo se resuelven los estados alcanzables. */
import java.util.HashMap;
import java.util.Map;

public class Ej07MochilaMemo {
    /** Clave del diccionario: record aporta equals() y hashCode(). */
    record Estado(int i, int w) { }

    private final int[] peso, valor;
    private final Map<Estado, Integer> memo = new HashMap<>();

    Ej07MochilaMemo(int[] peso, int[] valor) {
        this.peso = peso;
        this.valor = valor;
    }

    /** Mejor valor con los i primeros objetos y w unidades de capacidad libre. */
    int resolver(int i, int w) {
        if (i == 0) return 0;
        Estado e = new Estado(i, w);
        Integer guardado = memo.get(e);
        if (guardado != null) return guardado;
        int mejor = resolver(i - 1, w);
        if (peso[i - 1] <= w)
            mejor = Math.max(mejor, resolver(i - 1, w - peso[i - 1]) + valor[i - 1]);
        memo.put(e, mejor);
        return mejor;
    }

    public static void main(String[] args) {
        final int n = 5, cap = 1000;
        Ej07MochilaMemo m = new Ej07MochilaMemo(
            new int[] {412, 305, 523, 218, 607}, new int[] {9, 7, 12, 3, 14});

        System.out.println("Valor total: " + m.resolver(n, cap));
        System.out.println("Celdas de la tabla completa: " + (n + 1) * (cap + 1));
        System.out.println("Estados resueltos          : " + m.memo.size());
    }
}
