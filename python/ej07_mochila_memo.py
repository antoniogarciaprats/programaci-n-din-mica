"""Ejemplo 7. Mochila 0/1 descendente: solo se resuelven los estados alcanzables."""


def mochila_memo(peso: list[int], valor: list[int], cap: int) -> tuple[int, int]:
    """Devuelve el valor óptimo y el número de estados que se han resuelto."""
    memo: dict[tuple[int, int], int] = {}

    def resolver(i: int, w: int) -> int:
        """Mejor valor con los i primeros objetos y w de capacidad libre."""
        if i == 0:
            return 0
        if (i, w) not in memo:
            mejor = resolver(i - 1, w)
            if peso[i - 1] <= w:
                mejor = max(mejor, resolver(i - 1, w - peso[i - 1]) + valor[i - 1])
            memo[i, w] = mejor
        return memo[i, w]

    return resolver(len(peso), cap), len(memo)


if __name__ == "__main__":
    pesos, valores, cap = [412, 305, 523, 218, 607], [9, 7, 12, 3, 14], 1000
    total, estados = mochila_memo(pesos, valores, cap)
    print(f"Valor total: {total}")
    print(f"Celdas de la tabla completa: {(len(pesos) + 1) * (cap + 1)}")
    print(f"Estados resueltos          : {estados}")
