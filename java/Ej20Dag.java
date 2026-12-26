/** Ejemplo 20. Programación dinámica sobre un grafo acíclico: planificación. */
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;
import java.util.Queue;

public class Ej20Dag {
    static final String[] TAREA = {
        "Analisis", "Base datos", "Interfaz", "Servicio", "Pruebas", "Manual", "Entrega"
    };
    static final int[] DIAS = {4, 3, 6, 5, 4, 2, 1};
    static final int[][] ARCOS = {          // {u, v}: u debe terminar antes de v
        {0, 1}, {0, 2}, {1, 3}, {2, 4}, {3, 4}, {2, 5}, {4, 6}, {5, 6}, {0, 5}
    };

    public static void main(String[] args) {
        int n = TAREA.length;
        List<List<Integer>> sucesoras = new ArrayList<>();
        for (int u = 0; u < n; u++) sucesoras.add(new ArrayList<>());
        int[] grado = new int[n], inicio = new int[n], previa = new int[n];
        Arrays.fill(previa, -1);
        for (int[] a : ARCOS) {
            sucesoras.get(a[0]).add(a[1]);
            grado[a[1]]++;
        }

        Queue<Integer> cola = new ArrayDeque<>();       // tareas sin pendientes (Kahn)
        List<Integer> orden = new ArrayList<>();
        for (int u = 0; u < n; u++) if (grado[u] == 0) cola.add(u);
        while (!cola.isEmpty()) {
            int u = cola.remove();
            orden.add(u);
            for (int v : sucesoras.get(u)) {
                int fin = inicio[u] + DIAS[u];
                if (fin > inicio[v]) {                  // camino más largo hasta v
                    inicio[v] = fin;
                    previa[v] = u;
                }
                if (--grado[v] == 0) cola.add(v);
            }
        }
        if (orden.size() < n) throw new IllegalStateException("El grafo contiene un ciclo");

        int ultima = orden.get(0);
        for (int u : orden) {
            System.out.printf("%-10s inicio %2d, fin %2d%n", TAREA[u], inicio[u],
                              inicio[u] + DIAS[u]);
            if (inicio[u] + DIAS[u] > inicio[ultima] + DIAS[ultima]) ultima = u;
        }
        Deque<String> ruta = new ArrayDeque<>();
        for (int u = ultima; u != -1; u = previa[u]) ruta.addFirst(TAREA[u]);
        System.out.println("Duracion minima: " + (inicio[ultima] + DIAS[ultima]) + " dias");
        System.out.println("Ruta determinante: " + String.join(" -> ", ruta));
    }
}
