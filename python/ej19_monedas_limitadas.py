"""Ejemplo 19. Cambio con existencias limitadas de cada moneda."""
from math import inf


class Caja:
    def __init__(self, tipos: list[tuple[int, int]], maximo: int) -> None:
        """tipos: pares (valor, existencias).

        num[i][c]: mínimo de piezas para c con los i primeros tipos.
        uso[i][c]: unidades del tipo i que emplea esa solución.
        """
        self.tipos = tipos
        self.num = [[0] + [inf] * maximo]
        self.uso = [[0] * (maximo + 1)]
        for d, hay in tipos:
            previa, fila, usos = self.num[-1], [], []
            for c in range(maximo + 1):
                total, u = min((previa[c - u * d] + u, u)
                               for u in range(min(hay, c // d) + 1))
                fila.append(total)
                usos.append(u)
            self.num.append(fila)
            self.uso.append(usos)

    def cambio(self, c: int) -> str:
        total = self.num[-1][c]
        if total == inf:
            return "no hay cambio posible"
        partes = []
        for i in range(len(self.tipos), 0, -1):
            u, d = self.uso[i][c], self.tipos[i - 1][0]
            if u > 0:
                partes.append(f"{u}x{d}")
            c -= u * d
        return f"{total} piezas = {' '.join(partes)}"


if __name__ == "__main__":
    caja = Caja([(50, 1), (20, 4), (10, 0), (5, 1), (2, 5)], 200)
    for cantidad in (60, 77, 83, 3, 145):
        print(f"{cantidad:3d}: {caja.cambio(cantidad)}")
