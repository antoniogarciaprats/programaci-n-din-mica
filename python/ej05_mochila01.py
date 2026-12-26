"""Ejemplo 5. Mochila 0/1 con tabla completa y reconstrucción de la solución."""
from typing import NamedTuple


class Objeto(NamedTuple):
    nombre: str
    peso: int
    valor: int


def mochila(objetos: list[Objeto], cap: int) -> list[list[int]]:
    """v[i][w]: valor óptimo con los i primeros objetos y capacidad w."""
    v = [[0] * (cap + 1)]
    for o in objetos:
        previa = v[-1]
        v.append([
            max(previa[w], previa[w - o.peso] + o.valor) if o.peso <= w else previa[w]
            for w in range(cap + 1)
        ])
    return v


def elegidos(v: list[list[int]], objetos: list[Objeto], w: int) -> list[Objeto]:
    """Si el valor cambia al pasar de la fila i a la i-1, el objeto i se tomó."""
    lista = []
    for i in range(len(objetos), 0, -1):
        if v[i][w] != v[i - 1][w]:
            lista.append(objetos[i - 1])
            w -= objetos[i - 1].peso
    return lista


if __name__ == "__main__":
    objetos = [
        Objeto("Tableta", 4, 9), Objeto("Linterna", 3, 7), Objeto("Dron", 5, 12),
        Objeto("Libro", 2, 3), Objeto("Proyector", 6, 14),
    ]
    cap = 10
    v = mochila(objetos, cap)

    print("i\\w " + "".join(f"{w:4d}" for w in range(cap + 1)))
    for i, fila in enumerate(v):
        print(f"{i:3d} " + "".join(f"{x:4d}" for x in fila))

    print(f"Valor total: {v[-1][cap]}")
    seleccion = elegidos(v, objetos, cap)
    for o in seleccion:
        print(f"  {o.nombre:<10} peso {o.peso}, valor {o.valor}")
    print(f"Peso usado: {sum(o.peso for o in seleccion)} de {cap}")
