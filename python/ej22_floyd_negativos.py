"""Ejemplo 22. Floyd-Warshall con detección de ciclos negativos."""
from math import inf

ARCOS = [(0, 1, 4), (1, 2, 1), (2, 3, -5), (3, 1, 2), (3, 4, 6), (5, 0, 3), (5, 4, 7)]


def distancias(n: int, arcos):
    d = [[0 if i == j else inf for j in range(n)] for i in range(n)]
    for u, v, w in arcos:
        d[u][v] = w
    for k in range(n):
        for i in range(n):
            for j in range(n):
                d[i][j] = min(d[i][j], d[i][k] + d[k][j])
    return d


def acotar(d):
    """Pone -inf donde el camino puede pasar por un ciclo negativo."""
    n = len(d)
    en_ciclo = [k for k in range(n) if d[k][k] < 0]      # diagonal negativa
    final = [
        [-inf if any(d[i][t] < inf and d[t][j] < inf for t in en_ciclo) else d[i][j]
         for j in range(n)]
        for i in range(n)
    ]
    return en_ciclo, final


if __name__ == "__main__":
    en_ciclo, final = acotar(distancias(6, ARCOS))
    print("Nodos en ciclos negativos:", *en_ciclo)
    texto = {inf: "INF", -inf: "-INF"}
    for fila in final:
        print("".join(f"{texto.get(x, x):>6}" for x in fila))
