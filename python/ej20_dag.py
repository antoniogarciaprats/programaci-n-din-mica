"""Ejemplo 20. Programación dinámica sobre un grafo acíclico: planificación."""
import sys
from collections import defaultdict, deque

DIAS = {
    "Analisis": 4, "Base datos": 3, "Interfaz": 6, "Servicio": 5,
    "Pruebas": 4, "Manual": 2, "Entrega": 1,
}
ARCOS = [                                # (u, v): u debe terminar antes de v
    ("Analisis", "Base datos"), ("Analisis", "Interfaz"), ("Base datos", "Servicio"),
    ("Interfaz", "Pruebas"), ("Servicio", "Pruebas"), ("Interfaz", "Manual"),
    ("Pruebas", "Entrega"), ("Manual", "Entrega"), ("Analisis", "Manual"),
]


def planificar(dias, arcos):
    """Orden topológico (Kahn), inicio más temprano y tarea previa determinante."""
    sucesoras, grado = defaultdict(list), dict.fromkeys(dias, 0)
    for u, v in arcos:
        sucesoras[u].append(v)
        grado[v] += 1
    inicio, previa, orden = dict.fromkeys(dias, 0), dict.fromkeys(dias), []
    cola = deque(t for t in dias if grado[t] == 0)
    while cola:
        u = cola.popleft()
        orden.append(u)
        for v in sucesoras[u]:
            if inicio[u] + dias[u] > inicio[v]:      # camino más largo hasta v
                inicio[v] = inicio[u] + dias[u]
                previa[v] = u
            grado[v] -= 1
            if grado[v] == 0:
                cola.append(v)
    if len(orden) < len(dias):
        raise ValueError("El grafo contiene un ciclo")
    return orden, inicio, previa


if __name__ == "__main__":
    try:
        orden, inicio, previa = planificar(DIAS, ARCOS)
    except ValueError as error:
        sys.exit(str(error))
    fin = {t: inicio[t] + DIAS[t] for t in DIAS}
    for t in orden:
        print(f"{t:<10} inicio {inicio[t]:2d}, fin {fin[t]:2d}")

    ultima = max(orden, key=fin.get)
    ruta, t = [], ultima
    while t is not None:
        ruta.append(t)
        t = previa[t]
    print(f"Duracion minima: {fin[ultima]} dias")
    print("Ruta determinante:", " -> ".join(reversed(ruta)))
