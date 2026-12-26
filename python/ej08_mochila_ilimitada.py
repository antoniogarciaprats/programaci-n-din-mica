"""Ejemplo 8. Mochila ilimitada: cada tipo de objeto puede repetirse."""
from collections import Counter

TIPOS = [("Caja S", 3, 4), ("Caja M", 5, 8), ("Caja L", 7, 12), ("Caja XL", 9, 15)]


def mochila_ilimitada(cap: int) -> tuple[list[int], list[int]]:
    """Valor óptimo por capacidad e índice del último objeto añadido (-1: ninguno)."""
    v, ultimo = [0] * (cap + 1), [-1] * (cap + 1)
    for w in range(cap + 1):
        for i, (_, peso, valor) in enumerate(TIPOS):
            if peso <= w and v[w - peso] + valor > v[w]:
                v[w] = v[w - peso] + valor
                ultimo[w] = i
    return v, ultimo


if __name__ == "__main__":
    cap = 17
    v, ultimo = mochila_ilimitada(cap)
    for etiqueta, fila in (("w     :", range(cap + 1)), ("valor :", v), ("ultimo:", ultimo)):
        print(etiqueta + "".join(f"{x:3d}" for x in fila))
    print(f"Valor total: {v[cap]}")

    unidades, w = Counter(), cap
    while ultimo[w] != -1:
        unidades[ultimo[w]] += 1
        w -= TIPOS[ultimo[w]][1]
    for i in sorted(unidades):
        nombre, peso, valor = TIPOS[i]
        print(f"  {unidades[i]} x {nombre} (peso {peso}, valor {valor})")
    print(f"Capacidad sobrante: {w}")
