"""Ejemplo 16. Cadena de matrices: recursión pura frente a memorización."""


class Cadena:
    def __init__(self, p: list[int]) -> None:
        self.p = p
        self.memo: dict[tuple[int, int], int] = {}
        self.llamadas = 0

    def producto(self, i: int, k: int, j: int) -> int:
        return self.p[i - 1] * self.p[k] * self.p[j]

    def puro(self, i: int, j: int) -> int:
        self.llamadas += 1
        return min((self.puro(i, k) + self.puro(k + 1, j) + self.producto(i, k, j)
                    for k in range(i, j)), default=0)

    def con_memo(self, i: int, j: int) -> int:
        self.llamadas += 1
        if i == j:
            return 0
        if (i, j) not in self.memo:
            self.memo[i, j] = min(
                self.con_memo(i, k) + self.con_memo(k + 1, j) + self.producto(i, k, j)
                for k in range(i, j))
        return self.memo[i, j]


if __name__ == "__main__":
    print(f"{'n':>3} {'coste':>8} {'llamadas puras':>15} {'llamadas memo':>15}")
    for n in range(2, 13, 2):
        p = [5 + (i * 7) % 13 for i in range(n + 1)]
        a, b = Cadena(p), Cadena(p)
        coste = a.puro(1, n)
        if b.con_memo(1, n) != coste:
            raise RuntimeError("Discrepancia")
        print(f"{n:3d} {coste:8d} {a.llamadas:15d} {b.llamadas:15d}")
