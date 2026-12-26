"""Ejemplo 12. Comparador de textos por líneas basado en la LCS."""


def tabla_sufijos(a: list[str], b: list[str]) -> list[list[int]]:
    """t[i][j]: longitud de la LCS de los sufijos a[i:] y b[j:]."""
    t = [[0] * (len(b) + 1) for _ in range(len(a) + 1)]
    for i in reversed(range(len(a))):
        for j in reversed(range(len(b))):
            t[i][j] = t[i + 1][j + 1] + 1 if a[i] == b[j] else max(t[i + 1][j], t[i][j + 1])
    return t


def comparar(a: list[str], b: list[str]):
    """Genera pares (marca, línea): ' ' común, '-' borrada, '+' nueva."""
    t = tabla_sufijos(a, b)
    i = j = 0
    while i < len(a) or j < len(b):
        if i < len(a) and j < len(b) and a[i] == b[j]:
            yield " ", a[i]
            i, j = i + 1, j + 1
        elif j == len(b) or (i < len(a) and t[i + 1][j] >= t[i][j + 1]):
            yield "-", a[i]
            i += 1
        else:
            yield "+", b[j]
            j += 1


if __name__ == "__main__":
    antes = """\
servidor = produccion
puerto = 8080
cache = no
hilos = 4
registro = basico
idioma = es""".splitlines()
    despues = """\
servidor = produccion
puerto = 8443
tls = si
hilos = 4
registro = completo
idioma = es
zona = Europe/Madrid""".splitlines()

    cuenta = {" ": 0, "-": 0, "+": 0}
    for marca, linea in comparar(antes, despues):
        cuenta[marca] += 1
        print(marca, linea)
    print(f"Comunes: {cuenta[' ']}, borradas: {cuenta['-']}, nuevas: {cuenta['+']}")
