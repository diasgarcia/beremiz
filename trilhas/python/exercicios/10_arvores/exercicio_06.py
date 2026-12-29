"""Exercício 06 — Boss LeetCode #102: Percurso por Níveis (BFS)

Enunciado:
Dada a raiz de uma árvore binária, implemente a função percurso_por_niveis(raiz),
que devolve os valores dos seus nós agrupados nível por nível, da esquerda para
a direita (LeetCode #102 — Binary Tree Level Order Traversal).
Use uma fila (collections.deque) e controle o tamanho exato de cada nível antes
de enfileirar os filhos do nível seguinte. Para árvore vazia, devolva [].

Exemplos:
    percurso_por_niveis(None) -> []
    percurso_por_niveis(TreeNode(1)) -> [[1]]
    Árvore [3, 9, 20, None, None, 15, 7] -> [[3], [9, 20], [15, 7]]

Restrições:
    0 <= número de nós <= 10_000
    -10**6 <= no.val <= 10**6
    Não modifique a árvore recebida.
    Evite list.pop(0) como fila (use collections.deque com popleft).
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(n) — cada nó entra e sai da fila uma única vez.
    Espaço extra: O(n) — fila de largura máxima O(w) + lista de níveis.
"""

from __future__ import annotations

from collections import deque


class TreeNode:
    """Nó de árvore binária."""

    def __init__(
        self,
        val: int = 0,
        left: TreeNode | None = None,
        right: TreeNode | None = None,
    ) -> None:
        self.val = val
        self.left = left
        self.right = right


def _processar_nivel(fila: deque[TreeNode]) -> list[int]:
    nivel: list[int] = []
    for _ in range(len(fila)):
        no = fila.popleft()
        nivel.append(no.val)
        if no.left is not None:
            fila.append(no.left)
        if no.right is not None:
            fila.append(no.right)
    return nivel


def percurso_por_niveis(raiz: TreeNode | None) -> list[list[int]]:
    """Retorna os valores da árvore agrupados por nível via BFS."""

    if raiz is None:
        return []

    niveis: list[list[int]] = []
    fila: deque[TreeNode] = deque([raiz])
    while fila:
        niveis.append(_processar_nivel(fila))
    return niveis
