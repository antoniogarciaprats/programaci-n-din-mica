"""Ejemplo 21. Floyd-Warshall con reconstrucción de caminos."""
from math import inf

PESOS = [
    [0, 6, inf, 2, inf],
    [inf, 0, 3, inf, inf],
    [inf, inf, 0, inf, 4],
    [inf, 3, 9, 0, 12],
    [5, inf, -2, inf, 0],
]


def floyd_warshall(pesos):
    """Distancias mínimas y primer nodo del camino entre cada par."""
    n = len(pesos)
    d = [fila[:] for fila in pesos]                # copia: no altera la entrada
    sig = [[j if d[i][j] < inf else -1 for j in range(n)] for i in range(n)]
    for k in range(n):
        for i in range(n):
            for j in range(n):
                if d[i][k] + d[k][j] < d[i][j]:    # inf + x = inf: no hay que filtrar
                    d[i][j] = d[i][k] + d[k][j]
                    sig[i][j] = sig[i][k]
    return d, sig


def camino(sig, i: int, j: int) -> list[int]:
    if sig[i][j] == -1:
        return []                                  # j no es alcanzable
    nodos = [i]
    while i != j:
        i = sig[i][j]
        nodos.append(i)
    return nodos


def mostrar(titulo: str, matriz) -> None:
    print(titulo)
    for fila in matriz:
        print("".join(f"{'INF' if x == inf else x:>5}" for x in fila))


if __name__ == "__main__":
    d, sig = floyd_warshall(PESOS)
    mostrar("Matriz de pesos:", PESOS)
    mostrar("Distancias minimas:", d)
    mostrar("Siguiente nodo:", sig)
    for i, j in ((0, 2), (3, 0), (2, 1)):
        print(f"{i} -> {j} (coste {d[i][j]}):", " -> ".join(map(str, camino(sig, i, j))))
