"""Ejemplo 3. Corte de varillas: ingreso máximo y lista de cortes."""
from functools import cache

# PRECIO[k] = precio de venta de una pieza de longitud k
PRECIO = (0, 2, 4, 9, 13, 14, 17, 20, 24)


def piezas_posibles(n: int) -> range:
    """Longitudes de la primera pieza que caben en una varilla de longitud n."""
    return range(1, min(n, len(PRECIO) - 1) + 1)


@cache
def ingreso_memo(n: int) -> int:
    """Descendente: ingreso máximo de una varilla de longitud n."""
    return max((PRECIO[k] + ingreso_memo(n - k) for k in piezas_posibles(n)), default=0)


def ingreso_tabla(n: int) -> tuple[list[int], list[int]]:
    """Ascendente: ingreso óptimo y primera pieza para cada longitud 0..n."""
    ingreso, corte = [0] * (n + 1), [0] * (n + 1)
    for j in range(1, n + 1):
        for k in piezas_posibles(j):
            if PRECIO[k] + ingreso[j - k] > ingreso[j]:
                ingreso[j] = PRECIO[k] + ingreso[j - k]
                corte[j] = k
    return ingreso, corte


if __name__ == "__main__":
    n = 10
    ingreso, corte = ingreso_tabla(n)
    for etiqueta, fila in (("longitud: ", range(n + 1)),
                           ("ingreso : ", ingreso),
                           ("corte   : ", corte)):
        print(etiqueta + "".join(f"{v:4d}" for v in fila))
    print(f"Ingreso (descendente): {ingreso_memo(n)}")
    print(f"Ingreso (ascendente) : {ingreso[n]}")

    piezas, resto = [], n
    while resto > 0:
        piezas.append(corte[resto])
        resto -= corte[resto]
    print("Piezas:", *piezas)
