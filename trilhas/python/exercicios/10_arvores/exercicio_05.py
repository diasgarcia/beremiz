"""Exercício 05 — Simetria Estrutural de Árvore Binária

Enunciado:
Dada a raiz de uma árvore binária, implemente a função arvore_simetrica(raiz),
que devolve True se a árvore for um espelho de si mesma em torno do seu centro
(tanto na estrutura quanto nos valores dos nós), e False caso contrário.
Considere que uma árvore vazia (None) e uma árvore com apenas a raiz são
simétricas.

Exemplos:
    arvore_simetrica(None) -> True
    arvore_simetrica(TreeNode(1)) -> True
    Árvore [1, 2, 2, 3, 4, 4, 3] -> True
    Árvore [1, 2, 2, None, 3, None, 3] -> False

Restrições:
    0 <= número de nós <= 10_000
    -10**6 <= no.val <= 10**6
    Não modifique a árvore recebida.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(n) — compara cada par de nós espelhados no máximo uma vez.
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


def _espelhadas(esquerda: TreeNode | None, direita: TreeNode | None) -> bool:
    if esquerda is None and direita is None:
        return True
    if esquerda is None or direita is None:
        return False
    if esquerda.val != direita.val:
        return False
    return _espelhadas(esquerda.left, direita.right) and _espelhadas(
        esquerda.right, direita.left
    )


def arvore_simetrica(raiz: TreeNode | None) -> bool:
    """Retorna True se a árvore binária for simétrica em torno da raiz."""

    if raiz is None:
        return True
    return _espelhadas(raiz.left, raiz.right)
