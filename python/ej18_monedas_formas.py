"""Ejemplo 18. Número de formas de pagar: combinaciones y secuencias."""


def combinaciones(monedas: list[int], cantidad: int, traza: bool = False) -> int:
    """Moneda en el bucle exterior: 1+2 y 2+1 cuentan como una sola forma."""
    f = [1] + [0] * cantidad                    # f[0] = 1: no usar monedas
    for d in monedas:
        for c in range(d, cantidad + 1):
            f[c] += f[c - d]
        if traza:
            print(f"  hasta {d:2d}:" + "".join(f"{x:4d}" for x in f))
    return f[cantidad]


def secuencias(monedas: list[int], cantidad: int) -> int:
    """Cantidad en el bucle exterior: 1+2 y 2+1 cuentan como formas distintas."""
    f = [1] + [0] * cantidad
    for c in range(1, cantidad + 1):
        f[c] = sum(f[c - d] for d in monedas if d <= c)
    return f[cantidad]


if __name__ == "__main__":
    euro = [1, 2, 5, 10, 20, 50, 100, 200]
    print("Monedas {1, 2, 5}, cantidad 10")
    print("Combinaciones:", combinaciones([1, 2, 5], 10, traza=True))
    print("Secuencias   :", secuencias([1, 2, 5], 10))
    print("Formas de pagar 5 euros con monedas:", combinaciones(euro, 500))
