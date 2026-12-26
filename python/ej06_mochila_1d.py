"""Ejemplo 6. Mochila 0/1 con un vector: importancia del sentido del recorrido."""

CAP = 10
PESO = [4, 3, 5, 2, 6]
VALOR = [9, 7, 12, 3, 14]


def mostrar(v: list[int]) -> None:
    print("".join(f"{x:4d}" for x in v))


def mochila_descendente() -> int:
    """Correcto: capacidades en orden descendente."""
    v = [0] * (CAP + 1)
    for p, b in zip(PESO, VALOR):
        for w in range(CAP, p - 1, -1):
            v[w] = max(v[w], v[w - p] + b)
        mostrar(v)
    return v[CAP]


def mochila_ascendente() -> int:
    """Incorrecto para 0/1: reutiliza el objeto recién añadido."""
    v = [0] * (CAP + 1)
    for p, b in zip(PESO, VALOR):
        for w in range(p, CAP + 1):
            v[w] = max(v[w], v[w - p] + b)
        mostrar(v)
    return v[CAP]


if __name__ == "__main__":
    print("Recorrido descendente (mochila 0/1):")
    bien = mochila_descendente()
    print("Recorrido ascendente (repite objetos):")
    mal = mochila_ascendente()
    print(f"Resultado descendente: {bien}")
    print(f"Resultado ascendente : {mal}")
