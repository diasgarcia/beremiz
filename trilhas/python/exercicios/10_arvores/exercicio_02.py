"""Exercício 02 — Soma de Caminho da Raiz até uma Folha

Enunciado:
Dada a raiz de uma árvore binária e um inteiro alvo, implemente a função
tem_soma_caminho(raiz, alvo), que devolve True se existir ao menos um caminho
da raiz até uma folha cuja soma dos valores dos nós seja igual a alvo, e False
caso contrário.
Lembre-se de que uma folha é um nó sem filho esquerdo e sem filho direito
(um nó com apenas um filho não é folha, e uma árvore vazia nunca tem caminho).

Exemplos:
    tem_soma_caminho(None, 0) -> False
    tem_soma_caminho(TreeNode(5), 5) -> True
    tem_soma_caminho(TreeNode(1, left=TreeNode(2)), 1) -> False
    Árvore [5, 4, 8, 11, None, 13, 4, 7, 2] com alvo=22 -> True (5+4+11+2)

Restrições:
    0 <= número de nós <= 10_000
    -10**6 <= no.val <= 10**6
    -10**9 <= alvo <= 10**9
    Não modifique a árvore recebida.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(n) — visita cada nó no máximo uma vez.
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


def tem_soma_caminho(raiz: TreeNode | None, alvo: int) -> bool:
    """Verifica se há um caminho raiz-folha com soma igual a alvo."""

    if raiz is None:
        return False

    restante = alvo - raiz.val
    if raiz.left is None and raiz.right is None:
        return restante == 0

    return tem_soma_caminho(raiz.left, restante) or tem_soma_caminho(raiz.right, restante)
