"""Exercício 03 — Boss LeetCode #104: Profundidade Máxima de Árvore Binária

Enunciado:
Dada a raiz de uma árvore binária, implemente a função profundidade_maxima(raiz)
que retorna sua profundidade máxima (LeetCode #104 — Maximum Depth of Binary Tree).
A profundidade máxima é o número de nós ao longo do caminho mais longo desde a
raiz até a folha mais distante. Para árvore vazia, a profundidade é 0.

Exemplos:
    profundidade_maxima(None) -> 0
    profundidade_maxima(TreeNode(42)) -> 1
    Árvore [3, 9, 20, None, None, 15, 7] -> 3
    Árvore [1, None, 2] -> 2

Restrições:
    0 <= número de nós <= 10_000
    -10**6 <= no.val <= 10**6
    Não modifique a árvore recebida.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(n) — visita cada nó exatamente uma vez.
    Espaço extra: O(h) — altura da árvore na pilha de chamadas.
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


def profundidade_maxima(raiz: TreeNode | None) -> int:
    """Retorna a profundidade máxima (em nós) da árvore binária."""

    if raiz is None:
        return 0
    profundidade_esq = profundidade_maxima(raiz.left)
    profundidade_dir = profundidade_maxima(raiz.right)
    return 1 + (profundidade_esq if profundidade_esq > profundidade_dir else profundidade_dir)
