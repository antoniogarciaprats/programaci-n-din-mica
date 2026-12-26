/** Ejemplo 9. Suma de subconjuntos: reparto equilibrado de tareas en dos equipos. */
import java.util.Arrays;

public class Ej09Particion {
    static final int NADIE = -1, BASE = -2;

    static void listar(String equipo, int suma, int[] horas, boolean[] enA, boolean grupo) {
        StringBuilder sb = new StringBuilder("Equipo " + equipo + " (" + suma + " h):");
        for (int i = 0; i < horas.length; i++)
            if (enA[i] == grupo) sb.append(' ').append(horas[i]);
        System.out.println(sb);
    }

    public static void main(String[] args) {
        int[] horas = {13, 7, 21, 4, 18, 9, 5};
        int total = Arrays.stream(horas).sum();
        int mitad = total / 2;

        // primero[s]: tarea con la que se alcanzó la suma s por primera vez.
        int[] primero = new int[mitad + 1];
        Arrays.fill(primero, NADIE);
        primero[0] = BASE;
        for (int i = 0; i < horas.length; i++)
            for (int s = mitad; s >= horas[i]; s--)
                if (primero[s] == NADIE && primero[s - horas[i]] != NADIE) primero[s] = i;

        int suma = mitad;                        // mayor suma alcanzable <= mitad
        while (primero[suma] == NADIE) suma--;

        boolean[] enA = new boolean[horas.length];
        for (int s = suma; s > 0; s -= horas[primero[s]]) enA[primero[s]] = true;

        System.out.println("Total de horas: " + total);
        listar("A", suma, horas, enA, true);
        listar("B", total - suma, horas, enA, false);
        System.out.println("Diferencia: " + (total - 2 * suma));
    }
}
