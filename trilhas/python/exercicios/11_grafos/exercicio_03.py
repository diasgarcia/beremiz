"""Exercício 03 — Contagem de Componentes Conexos

Enunciado:
Dado um grafo não-direcionado com n vértices (0 a n - 1) e uma lista de arestas
(u, v), implemente a função contar_componentes(n, arestas), que devolve a
quantidade de componentes conexos do grafo.
Cada vértice isolado (sem nenhuma aresta incidente) conta como um componente
próprio. Um grafo vazio (n == 0) possui 0 componentes.

Exemplos:
    contar_componentes(0, []) -> 0
    contar_componentes(4, []) -> 4
    contar_componentes(5, [(0, 1), (1, 2), (3, 4)]) -> 2
    contar_componentes(5, [(0, 1), (1, 2), (2, 3), (3, 4)]) -> 1

Restrições:
    0 <= n <= 50_000
    0 <= len(arestas) <= 100_000
    Pode haver ciclos, auto-laços e arestas repetidas.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(V + E) — cada vértice entra na pilha/fila exatamente uma vez.
    Espaço extra: O(V + E) — lista de adjacência e conjunto de visitados.
"""

from __future__ import annotations


def _explorar_componente(
    inicio: int,
    grafo: list[list[int]],
    visitados: list[bool],
) -> None:
    visitados[inicio] = True
    pilha = [inicio]
    while pilha:
        atual = pilha.pop()
        for vizinho in grafo[atual]:
            if not visitados[vizinho]:
                visitados[vizinho] = True
                pilha.append(vizinho)


def contar_componentes(n: int, arestas: list[tuple[int, int]]) -> int:
    """Retorna o número de componentes conexos do grafo não-direcionado."""

    if n <= 0:
        return 0

    grafo: list[list[int]] = [[] for _ in range(n)]
    for u, v in arestas:
        grafo[u].append(v)
        if u != v:
            grafo[v].append(u)

    visitados = [False] * n
    componentes = 0
    for vertice in range(n):
        if not visitados[vertice]:
            componentes += 1
            _explorar_componente(vertice, grafo, visitados)
    return componentes
