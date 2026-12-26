"""Ejemplo 23. Cierre transitivo: Warshall clásico y con filas de bits."""

MODULOS = ["app", "web", "api", "datos", "log", "pruebas"]
ARCOS = [(0, 1), (0, 2), (1, 2), (2, 3), (3, 4), (5, 0)]     # (a, b): a depende de b


def warshall(r: list[list[bool]]) -> None:
    n = len(r)
    for k in range(n):
        for i in range(n):
            for j in range(n):
                r[i][j] = r[i][j] or (r[i][k] and r[k][j])


def warshall_bits(fila: list[int]) -> None:
    """Cada fila es un entero: el bit j vale 1 si i alcanza j."""
    for k in range(len(fila)):
        for i in range(len(fila)):
            if fila[i] >> k & 1:
                fila[i] |= fila[k]


if __name__ == "__main__":
    n = len(MODULOS)
    r = [[False] * n for _ in range(n)]
    fila = [0] * n
    for a, b in ARCOS:
        r[a][b] = True
        fila[a] |= 1 << b
    warshall(r)
    warshall_bits(fila)

    for i, nombre in enumerate(MODULOS):
        bits = " ".join(str(int(x)) for x in r[i])
        print(" ".join([f"{nombre:<8} {bits}   depende de:"]
                       + [MODULOS[j] for j in range(n) if r[i][j]]))
    iguales = all(r[i][j] == bool(fila[i] >> j & 1) for i in range(n) for j in range(n))
    print("Las dos versiones coinciden:", "si" if iguales else "no")
