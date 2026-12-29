"""Exercício 06 — Boss LeetCode #133: Clonar Grafo com Ciclos

Enunciado:
Dado um ponteiro para um nó de um grafo conexo não-direcionado representado
por instâncias de Node (com atributos val e neighbors), implemente a função
clonar_grafo(no), que devolve uma cópia profunda (deep copy) do grafo inteiro
(LeetCode #133 — Clone Graph).
Nenhum nó da estrutura devolvida pode ser a mesma instância em memória de um nó
do grafo original, mas todos os valores e conexões de vizinhança (incluindo
ciclos e auto-laços) devem ser preservados fielmente.
Se no for None, devolva None.

Exemplos:
    clonar_grafo(None) -> None
    Nó isolado Node(1, []) -> novo Node(1, []) (clone is not original)
    Ciclo 1 -- 2 -- 3 -- 4 -- 1 -> cópia independente com as mesmas arestas

Restrições:
    0 <= número de nós <= 10_000
    Todos os nós têm valores únicos.
    Pode haver ciclos e auto-laços.
    Não modifique os nós do grafo original.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(V + E) — visita cada nó e cada aresta exatamente uma vez.
    Espaço extra: O(V) — mapa de nó original para cópia e fila da busca.
"""

from __future__ import annotations

from collections import deque


class Node:
    """Nó de grafo não-direcionado com lista de vizinhos."""

    def __init__(
        self,
        val: int = 0,
        neighbors: list[Node] | None = None,
    ) -> None:
        self.val = val
        self.neighbors: list[Node] = list(neighbors) if neighbors is not None else []


def clonar_grafo(no: Node | None) -> Node | None:
    """Cria uma cópia profunda de um grafo possivelmente cíclico usando mapa de nós."""

    if no is None:
        return None

    clones: dict[Node, Node] = {no: Node(no.val)}
    fila: deque[Node] = deque([no])

    while fila:
        atual = fila.popleft()
        copia_atual = clones[atual]
        for vizinho in atual.neighbors:
            if vizinho not in clones:
                clones[vizinho] = Node(vizinho.val)
                fila.append(vizinho)
            copia_atual.neighbors.append(clones[vizinho])

    return clones[no]
