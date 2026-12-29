"""Exercício 04 — Menor Caminho em Grafo Não Ponderado (BFS)

Enunciado:
Dado um grafo não-direcionado e não-ponderado com n vértices (0 a n - 1), uma
lista de arestas (u, v), um vértice origem e um vértice destino, implemente a
função menor_distancia(n, arestas, origem, destino), que retorna o menor número
de arestas entre origem e destino.
Se destino não for alcançável a partir de origem (ou se n == 0), retorne -1.
Se origem == destino (com n > 0), retorne 0.
Use BFS com collections.deque marcando cada vértice como visitado no momento em
que ele entra na fila.

Exemplos:
    menor_distancia(0, [], 0, 0) -> -1
    menor_distancia(1, [], 0, 0) -> 0
    menor_distancia(4, [(0, 1), (1, 2), (2, 3), (0, 3)], 0, 3) -> 1
    menor_distancia(4, [(0, 1), (2, 3)], 0, 3) -> -1

Restrições:
    0 <= n <= 50_000
    0 <= len(arestas) <= 100_000
    Quando n > 0: 0 <= origem, destino < n.
    Evite list.pop(0) como fila (use collections.deque com popleft).
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(V + E) — cada vértice entra na fila no máximo uma vez.
    Espaço extra: O(V + E) — lista de adjacência, vetor de distâncias e fila.
"""

from __future__ import annotations

from collections import deque


def _montar_grafo(n: int, arestas: list[tuple[int, int]]) -> list[list[int]]:
    grafo: list[list[int]] = [[] for _ in range(n)]
    for u, v in arestas:
        grafo[u].append(v)
        if u != v:
            grafo[v].append(u)
    return grafo


def menor_distancia(
    n: int,
    arestas: list[tuple[int, int]],
    origem: int,
    destino: int,
) -> int:
    """Retorna a menor distância (em arestas) entre origem e destino via BFS."""

    if n <= 0:
        return -1
    if origem == destino:
        return 0

    grafo = _montar_grafo(n, arestas)
    distancias = [-1] * n
    distancias[origem] = 0
    fila: deque[int] = deque([origem])

    while fila:
        atual = fila.popleft()
        prox_dist = distancias[atual] + 1
        for vizinho in grafo[atual]:
            if vizinho == destino:
                return prox_dist
            if distancias[vizinho] == -1:
                distancias[vizinho] = prox_dist
                fila.append(vizinho)

    return -1
