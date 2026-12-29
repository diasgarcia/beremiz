"""Exercício 04 — Boss LeetCode #226: Inverter Árvore Binária

Enunciado:
Dada a raiz de uma árvore binária, implemente a função inverter_arvore(raiz),
que inverte a árvore espelhando cada nó (trocando as subárvores esquerda e
direita recursivamente) e devolve sua raiz (LeetCode #226 — Invert Binary Tree).
A operação pode ser feita in-place nos nós recebidos.

Exemplos:
    inverter_arvore(None) -> None
    inverter_arvore(TreeNode(1)) -> [1]
    Árvore [4, 2, 7, 1, 3, 6, 9] -> [4, 7, 2, 9, 6, 3, 1]
    Árvore [2, 1, 3] -> [2, 3, 1]

Restrições:
    0 <= número de nós <= 10_000
    -10**6 <= no.val <= 10**6
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(n) — troca os ponteiros de cada nó uma única vez.
    Espaço extra: O(h) — pilha de recursão proporcional à altura da árvore.
"""

from __future__ import annotations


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


def inverter_arvore(raiz: TreeNode | None) -> TreeNode | None:
    """Espelha recursivamente a árvore binária e retorna a raiz."""

    if raiz is None:
        return None

    nova_esquerda = inverter_arvore(raiz.right)
    nova_direita = inverter_arvore(raiz.left)
    raiz.left = nova_esquerda
    raiz.right = nova_direita
    return raiz
