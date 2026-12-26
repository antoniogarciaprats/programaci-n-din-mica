"""Ejemplo 27. Todas las soluciones óptimas de una mochila 0/1."""

OBJETOS = [("A", 4, 9), ("B", 3, 7), ("C", 5, 12), ("D", 2, 4), ("E", 6, 13), ("F", 1, 2)]
CAP = 10


def rellenar(objetos, cap: int):
    """Tablas de valor óptimo y de cantidad de selecciones que lo alcanzan."""
    v, num = [[0] * (cap + 1)], [[1] * (cap + 1)]
    for _, peso, valor in objetos:
        fila, cuenta = [], []
        for w in range(cap + 1):
            sin = v[-1][w]
            con = v[-1][w - peso] + valor if peso <= w else -1
            mejor = max(sin, con)
            fila.append(mejor)
            cuenta.append((num[-1][w] if sin == mejor else 0)
                          + (num[-1][w - peso] if con == mejor else 0))
        v.append(fila)
        num.append(cuenta)
    return v, num


def enumerar(v, i: int, w: int):
    """Vuelta atrás guiada por la tabla: solo sigue las decisiones óptimas."""
    if i == 0:
        yield []
        return
    nombre, peso, valor = OBJETOS[i - 1]
    if v[i][w] == v[i - 1][w]:
        yield from enumerar(v, i - 1, w)
    if peso <= w and v[i][w] == v[i - 1][w - peso] + valor:
        for resto in enumerar(v, i - 1, w - peso):
            yield resto + [nombre]


if __name__ == "__main__":
    v, num = rellenar(OBJETOS, CAP)
    n = len(OBJETOS)
    print(f"Valor total: {v[n][CAP]}")
    print(f"Selecciones que lo alcanzan: {num[n][CAP]}")
    for seleccion in enumerar(v, n, CAP):
        print("  {" + ", ".join(seleccion) + "}")
