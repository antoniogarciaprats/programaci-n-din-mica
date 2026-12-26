"""Ejemplo 26. Arbitraje de divisas como búsqueda de un ciclo negativo."""
from math import log

DIVISAS = ["EUR", "USD", "GBP", "CHF"]
# TASA[i][j]: unidades de j que se obtienen por una de i (datos ficticios).
TASA = [
    [1.0000, 1.1000, 0.8500, 0.9600],
    [0.9050, 1.0000, 0.7750, 0.8700],
    [1.1700, 1.2850, 1.0000, 1.1450],
    [1.0350, 1.1400, 0.8650, 1.0000],
]
EPS = 1e-12


def buscar_arbitraje(tasa) -> list[int]:
    """Ciclo de divisas cuyo producto de tasas es mayor que 1 (vacío si no hay)."""
    n = len(tasa)
    d, pred, x = [0.0] * n, [-1] * n, -1
    for _ in range(n):
        x = -1
        for u in range(n):
            for v in range(n):
                w = -log(tasa[u][v])               # producto > 1  <=>  suma < 0
                if u != v and d[u] + w < d[v] - EPS:
                    d[v], pred[v], x = d[u] + w, u, v
    if x == -1:
        return []
    for _ in range(n):
        x = pred[x]
    ciclo, v = [x], pred[x]
    while v != x:
        ciclo.append(v)
        v = pred[v]
    ciclo.reverse()
    ini = ciclo.index(min(ciclo))
    return ciclo[ini:] + ciclo[:ini]


if __name__ == "__main__":
    ciclo = buscar_arbitraje(TASA)
    if not ciclo:
        print("No hay oportunidad de arbitraje")
    else:
        importe = 1000.0
        print(f"Inicio: {importe:.2f} {DIVISAS[ciclo[0]]}")
        for a, b in zip(ciclo, ciclo[1:] + ciclo[:1]):
            importe *= TASA[a][b]
            print(f"  {DIVISAS[a]} -> {DIVISAS[b]} a {TASA[a][b]:.4f}: "
                  f"{importe:.2f} {DIVISAS[b]}")
        print(f"Ganancia: {(importe / 1000.0 - 1.0) * 100.0:.3f} %")
