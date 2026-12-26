"""Ejemplo 25. Extracción de un ciclo negativo con Bellman-Ford."""


def ciclo_negativo(arcos, n: int) -> list[int]:
    """Nodos de un ciclo negativo (lista vacía si no hay).

    Empezar con d = 0 equivale a añadir un origen ficticio unido a todos los nodos.
    """
    d, pred, x = [0] * n, [-1] * n, -1
    for _ in range(n):
        x = -1
        for u, v, w in arcos:
            if d[u] + w < d[v]:
                d[v], pred[v], x = d[u] + w, u, v
        if x == -1:
            return []                           # estabilizado: no hay ciclo
    for _ in range(n):
        x = pred[x]                             # garantiza estar en el ciclo

    ciclo, v = [x], pred[x]
    while v != x:
        ciclo.append(v)
        v = pred[v]
    ciclo.reverse()                             # sentido de los arcos
    ini = ciclo.index(min(ciclo))
    return ciclo[ini:] + ciclo[:ini]


def analizar(nombre: str, arcos, n: int) -> None:
    ciclo = ciclo_negativo(arcos, n)
    if not ciclo:
        print(f"{nombre}: sin ciclos negativos")
        return
    peso = {(u, v): w for u, v, w in arcos}
    cerrado = ciclo + ciclo[:1]
    total = sum(peso[par] for par in zip(cerrado, cerrado[1:]))
    print(f"{nombre}: {' -> '.join(map(str, cerrado))}  (peso {total})")


if __name__ == "__main__":
    analizar("Grafo 1", [(0, 1, 3), (1, 2, 4), (2, 3, -6), (3, 4, 1),
                         (4, 2, 2), (3, 1, 1), (4, 5, 5)], 6)
    analizar("Grafo 2", [(0, 1, 3), (1, 2, 4), (2, 3, -6), (3, 4, 1),
                         (4, 2, 6), (3, 1, 3), (4, 5, 5)], 6)
