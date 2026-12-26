/** Ejemplo 8. Mochila ilimitada: cada tipo de objeto puede repetirse. */
import java.util.Arrays;
import java.util.stream.IntStream;

public class Ej08MochilaIlimitada {
    record Tipo(String nombre, int peso, int valor) { }

    static final Tipo[] TIPOS = {
        new Tipo("Caja S", 3, 4), new Tipo("Caja M", 5, 8),
        new Tipo("Caja L", 7, 12), new Tipo("Caja XL", 9, 15)
    };

    static void mostrar(String etiqueta, int[] v) {
        StringBuilder sb = new StringBuilder(etiqueta);
        for (int x : v) sb.append(String.format("%3d", x));
        System.out.println(sb);
    }

    public static void main(String[] args) {
        final int cap = 17;
        int[] v = new int[cap + 1], ultimo = new int[cap + 1];
        Arrays.fill(ultimo, -1);                     // -1: no se añade ningún objeto

        for (int w = 0; w <= cap; w++)
            for (int i = 0; i < TIPOS.length; i++) {
                Tipo t = TIPOS[i];
                if (t.peso() <= w && v[w - t.peso()] + t.valor() > v[w]) {
                    v[w] = v[w - t.peso()] + t.valor();
                    ultimo[w] = i;
                }
            }

        mostrar("w     :", IntStream.rangeClosed(0, cap).toArray());
        mostrar("valor :", v);
        mostrar("ultimo:", ultimo);
        System.out.println("Valor total: " + v[cap]);

        int[] unidades = new int[TIPOS.length];
        int w = cap;
        while (ultimo[w] != -1) {
            unidades[ultimo[w]]++;
            w -= TIPOS[ultimo[w]].peso();
        }
        for (int i = 0; i < TIPOS.length; i++)
            if (unidades[i] > 0)
                System.out.printf("  %d x %s (peso %d, valor %d)%n", unidades[i],
                                  TIPOS[i].nombre(), TIPOS[i].peso(), TIPOS[i].valor());
        System.out.println("Capacidad sobrante: " + w);
    }
}
