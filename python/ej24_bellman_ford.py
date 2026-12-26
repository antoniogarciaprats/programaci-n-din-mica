"""Ejemplo 24. Bellman-Ford con parada anticipada y reconstrucción de caminos."""
import sys
from math import inf

ARCOS = [
    (4, 5, 2), (3, 4, 1), (1, 3, 3), (2, 1, -4), (0, 1, 7),
    (0, 2, 6), (2, 4, 9), (1, 4, 5), (3, 5, 8),
]


def bellman_ford(n: int, arcos, origen: int):
    """Distancias y predecesores; ValueError si hay un ciclo negativo alcanzable."""
    d, pred = [inf] * n, [None] * n
    d[origen] = 0
    for pasada in range(1, n + 1):
        cambio = False
        for u, v, w in arcos:
            if d[u] + w < d[v]:
                d[v], pred[v] = d[u] + w, u
                cambio = True
        if not cambio:
            print(f"Pasada {pasada}: sin cambios, fin")
            return d, pred
        print(f"Pasada {pasada}:" + "".join(f"{'INF' if x == inf else x:>5}" for x in d))
    raise ValueError("Existe un ciclo negativo alcanzable")   # la pasada n mejoró algo


def camino(pred, v: int) -> list[int]:
    nodos = []
    while v is not None:
        nodos.append(v)
        v = pred[v]
    return nodos[::-1]


if __name__ == "__main__":
    try:
        d, pred = bellman_ford(6, ARCOS, 0)
    except ValueError as error:
        sys.exit(str(error))
    for v, coste in enumerate(d):
        print(f"Hasta {v}: coste {coste:3d}, camino", " -> ".join(map(str, camino(pred, v))))
