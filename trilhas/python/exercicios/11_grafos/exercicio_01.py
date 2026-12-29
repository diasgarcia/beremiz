"""Exercício 01 — Construção de Lista de Adjacência

Enunciado:
Dado um número n de vértices numerados de 0 a n - 1, uma lista de arestas
(u, v) e um booleano direcionado (padrão False), implemente a função
construir_adjacencia(n, arestas, direcionado=False), que retorna a lista de
adjacência do grafo: uma lista de n listas, onde adjacencia[u] contém os
vizinhos alcançáveis diretamente a partir de u na ordem em que as arestas
aparecem.
Em grafos não-direcionados (direcionado=False), cada aresta (u, v) adiciona v
em adjacencia[u] e u em adjacencia[v], exceto quando u == v (auto-laço), caso
em que o vértice deve ser adicionado apenas uma vez em adjacencia[u].

Exemplos:
    construir_adjacencia(0, []) -> []
    construir_adjacencia(3, []) -> [[], [], []]
    construir_adjacencia(3, [(0, 1), (1, 2)]) -> [[1], [0, 2], [1]]
    construir_adjacencia(3, [(0, 1), (1, 2)], direcionado=True) -> [[1], [2], []]
    construir_adjacencia(2, [(0, 0)]) -> [[0], []]

Restrições:
    0 <= n <= 50_000
    0 <= len(arestas) <= 100_000
    0 <= u, v < n para toda aresta (u, v).
    Crie n listas independentes (evite [[]]*n).
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(V + E) — inicializa n listas e insere cada aresta em O(1).
    Espaço extra: O(V + E) — armazenamento da lista de adjacência.
"""

from __future__ import annotations


def construir_adjacencia(
    n: int,
    arestas: list[tuple[int, int]],
    direcionado: bool = False,
) -> list[list[int]]:
    """Constrói a lista de adjacência direcionada ou não-direcionada."""

    adjacencia: list[list[int]] = [[] for _ in range(n)]
    for u, v in arestas:
        adjacencia[u].append(v)
        if not direcionado and u != v:
            adjacencia[v].append(u)
    return adjacencia
