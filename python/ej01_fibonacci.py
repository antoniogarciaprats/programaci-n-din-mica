"""Ejemplo 1. Sucesión de Fibonacci: de la recursión pura al espacio constante."""

llamadas = 0                    # contador de invocaciones recursivas


def fib_puro(n: int) -> int:
    """Recursión directa. Repite subproblemas: coste exponencial."""
    global llamadas
    llamadas += 1
    return n if n < 2 else fib_puro(n - 1) + fib_puro(n - 2)


def fib_memo(n: int, memo: dict[int, int]) -> int:
    """Descendente: cada resultado se guarda en el diccionario memo."""
    global llamadas
    llamadas += 1
    if n < 2:
        return n
    if n not in memo:
        memo[n] = fib_memo(n - 1, memo) + fib_memo(n - 2, memo)
    return memo[n]


def fib_tabla(n: int) -> int:
    """Ascendente con tabla completa."""
    t = [0, 1] + [0] * (n - 1)
    for i in range(2, n + 1):
        t[i] = t[i - 1] + t[i - 2]
    return t[n]


def fib_dos(n: int) -> int:
    """Ascendente que conserva solo los dos últimos valores."""
    if n == 0:
        return 0
    a, b = 0, 1                 # a = F(i-2), b = F(i-1)
    for _ in range(2, n + 1):
        a, b = b, a + b
    return b


if __name__ == "__main__":
    n = 30
    print(f"n = {n}")
    r = fib_puro(n)
    print(f"Recursivo puro    : {r}  (llamadas: {llamadas})")
    llamadas = 0
    r = fib_memo(n, {})
    print(f"Con memoria       : {r}  (llamadas: {llamadas})")
    print(f"Tabla completa    : {fib_tabla(n)}  (celdas: {n + 1})")
    print(f"Dos variables     : {fib_dos(n)}  (celdas: 2)")
    # Python no tiene límite de 64 bits; se usa 92 para igualar los demás lenguajes.
    print(f"Mayor valor exacto: F(92) = {fib_dos(92)}")
