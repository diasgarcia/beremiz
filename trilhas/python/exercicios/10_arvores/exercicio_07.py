"""Exercício 07 — Boss LeetCode #98: Validar Árvore Binária de Busca (BST)

Enunciado:
Dada a raiz de uma árvore binária, implemente a função validar_bst(raiz), que
determina se ela é uma Árvore Binária de Busca (BST) válida
(LeetCode #98 — Validate Binary Search Tree).
Uma BST é válida quando, para todo nó:
  - todos os nós da sua subárvore esquerda têm valores estritamente menores
    que o valor do nó;
  - todos os nós da sua subárvore direita têm valores estritamente maiores
    que o valor do nó;
  - ambas as subárvores também são BSTs válidas.
Propague limites (minimo, maximo) de cima para baixo para capturar violações em
netos ou níveis mais profundos e rejeitar duplicados. Uma árvore vazia é válida.

Exemplos:
    validar_bst(None) -> True
    validar_bst(TreeNode(0)) -> True
    Árvore [2, 1, 3] -> True
    Árvore [5, 1, 4, None, None, 3, 6] -> False
    Árvore [10, 5, 15, None, None, 6, 20] -> False (neto 6 viola limite > 10)
    Árvore [2, 2, 2] -> False (duplicados são inválidos)

Restrições:
    0 <= número de nós <= 10_000
    -2**31 <= no.val <= 2**31 - 1
    Não modifique a árvore recebida.
    Não use sentinelas numéricas fixas que possam colidir com valores negativos.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(n) — cada nó é validado no máximo uma vez.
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


def _dentro_dos_limites(
    no: TreeNode | None,
    limite_min: int | None,
    limite_max: int | None,
) -> bool:
    if no is None:
        return True
    if limite_min is not None and no.val <= limite_min:
        return False
    if limite_max is not None and no.val >= limite_max:
        return False
    return _dentro_dos_limites(no.left, limite_min, no.val) and _dentro_dos_limites(
        no.right, no.val, limite_max
    )


def validar_bst(raiz: TreeNode | None) -> bool:
    """Retorna True se a árvore satisfizer as propriedades estritas de BST."""

    return _dentro_dos_limites(raiz, None, None)
