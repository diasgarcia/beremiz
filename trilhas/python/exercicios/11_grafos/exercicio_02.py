"""Exercício 02 — Existência de Caminho com DFS e Visitados

Enunciado:
Dado um grafo não-direcionado com n vértices (0 a n - 1), uma lista de arestas
(u, v), um vértice origem e um vértice destino, implemente a função
existe_caminho(n, arestas, origem, destino), que devolve True se existir ao
menos um caminho entre origem e destino, e False caso contrário.
Se n == 0, devolva False. Se origem == destino (dentro dos limites válidos),
devolva True. Use DFS iterativa com conjunto de visitados para lidar com ciclos
e grafos profundos sem risco de loop infinito ou estouro de recursão.

Exemplos:
    existe_caminho(0, [], 0, 0) -> False
    existe_caminho(1, [], 0, 0) -> True
    existe_caminho(3, [(0, 1), (1, 2), (2, 0)], 0, 2) -> True
    existe_caminho(6, [(0, 1), (0, 2), (3, 5), (5, 4), (4, 3)], 0, 5) -> False

Restrições:
    0 <= n <= 50_000
    0 <= len(arestas) <= 100_000
    Quando n > 0: 0 <= origem, destino < n.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(V + E) — cada vértice e cada aresta são visitados no máximo uma vez.
    Espaço extra: O(V + E) — lista de adjacência, conjunto visitados e pilha.
"""

from __future__ import annotations


def _montar_grafo(n: int, arestas: list[tuple[int, int]]) -> list[list[int]]:
    grafo: list[list[int]] = [[] for _ in range(n)]
    for u, v in arestas:
        grafo[u].append(v)
        if u != v:
            grafo[v].append(u)
    return grafo


def existe_caminho(
    n: int,
    arestas: list[tuple[int, int]],
    origem: int,
    destino: int,
) -> bool:
    """Verifica por DFS iterativa se destino é alcançável a partir de origem."""

    if n <= 0:
        return False
    if origem == destino:
        return True

    grafo = _montar_grafo(n, arestas)
    visitados: set[int] = {origem}
    pilha: list[int] = [origem]

    while pilha:
        atual = pilha.pop()
        for vizinho in grafo[atual]:
            if vizinho == destino:
                return True
            if vizinho not in visitados:
                visitados.add(vizinho)
                pilha.append(vizinho)

    return False
