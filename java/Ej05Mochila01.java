/** Ejemplo 5. Mochila 0/1 con tabla completa y reconstrucción de la solución. */
import java.util.ArrayList;
import java.util.List;

public class Ej05Mochila01 {
    record Objeto(String nombre, int peso, int valor) { }

    /** v[i][w]: valor óptimo con los i primeros objetos y capacidad w. */
    static int[][] mochila(List<Objeto> obj, int cap) {
        int[][] v = new int[obj.size() + 1][cap + 1];
        for (int i = 1; i <= obj.size(); i++) {
            Objeto o = obj.get(i - 1);
            for (int w = 0; w <= cap; w++) {
                v[i][w] = v[i - 1][w];                                  // no se toma
                if (o.peso() <= w)                                      // se toma
                    v[i][w] = Math.max(v[i][w], v[i - 1][w - o.peso()] + o.valor());
            }
        }
        return v;
    }

    /** Si el valor cambia al pasar de la fila i a la i-1, el objeto i se tomó. */
    static List<Objeto> elegidos(int[][] v, List<Objeto> obj, int w) {
        List<Objeto> lista = new ArrayList<>();
        for (int i = obj.size(); i > 0; i--)
            if (v[i][w] != v[i - 1][w]) {
                lista.add(obj.get(i - 1));
                w -= obj.get(i - 1).peso();
            }
        return lista;
    }

    public static void main(String[] args) {
        List<Objeto> obj = List.of(
            new Objeto("Tableta", 4, 9), new Objeto("Linterna", 3, 7),
            new Objeto("Dron", 5, 12), new Objeto("Libro", 2, 3),
            new Objeto("Proyector", 6, 14));
        final int cap = 10;
        int[][] v = mochila(obj, cap);

        System.out.print("i\\w ");
        for (int w = 0; w <= cap; w++) System.out.printf("%4d", w);
        System.out.println();
        for (int i = 0; i < v.length; i++) {
            System.out.printf("%3d ", i);
            for (int x : v[i]) System.out.printf("%4d", x);
            System.out.println();
        }

        System.out.println("Valor total: " + v[obj.size()][cap]);
        int peso = 0;
        for (Objeto o : elegidos(v, obj, cap)) {
            System.out.printf("  %-10s peso %d, valor %d%n", o.nombre(), o.peso(), o.valor());
            peso += o.peso();
        }
        System.out.println("Peso usado: " + peso + " de " + cap);
    }
}
