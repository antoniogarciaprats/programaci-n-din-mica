"""Ejemplo 17. Cambio con el menor número de monedas."""
from math import inf


def cambio(monedas: list[int], cantidad: int) -> list[int] | None:
    """Monedas del cambio óptimo, o None si no existe."""
    num = [0] + [inf] * cantidad
    ultima = [0] * (cantidad + 1)
    for c in range(1, cantidad + 1):
        for d in monedas:
            if d <= c and num[c - d] + 1 < num[c]:
                num[c] = num[c - d] + 1
                ultima[c] = d
    if num[cantidad] == inf:
        return None
    usadas = []
    while cantidad > 0:
        usadas.append(ultima[cantidad])
        cantidad -= ultima[cantidad]
    return usadas


def voraz(monedas: list[int], cantidad: int) -> int | None:
    """Siempre la mayor moneda posible (monedas en orden ascendente)."""
    total = 0
    for d in reversed(monedas):
        unidades, cantidad = divmod(cantidad, d)
        total += unidades
    return total if cantidad == 0 else None


def resolver(monedas: list[int], cantidad: int) -> None:
    print(f"Monedas {{{', '.join(map(str, monedas))}}}, cantidad {cantidad}")
    v = voraz(monedas, cantidad)
    print("  Voraz   :", "no encuentra cambio" if v is None else f"{v} monedas")
    usadas = cambio(monedas, cantidad)
    if usadas is None:
        print("  Dinamica: imposible")
    else:
        print(f"  Dinamica: {len(usadas)} monedas:", *usadas)


if __name__ == "__main__":
    resolver([1, 7, 10], 14)
    resolver([4, 6, 9], 12)
    resolver([4, 6, 9], 11)
    resolver([1, 2, 5, 10, 20, 50], 88)
