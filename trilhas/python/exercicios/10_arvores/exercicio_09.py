"""Exercício 09 — Menor Ancestral Comum (LCA)

Enunciado:
Dada a raiz de uma árvore binária com valores únicos e dois inteiros p e q
presentes na árvore, implemente a função menor_ancestral_comum(raiz, p, q),
que devolve o valor do menor ancestral comum (Lowest Common Ancestor) de p e q.
O menor ancestral comum é o nó mais profundo da árvore que possui tanto p
quanto q como descendentes (um nó pode ser descendente de si mesmo).
Se raiz for None, devolva None.

Exemplos:
    menor_ancestral_comum(None, 1, 2) -> None
    Árvore [3, 5, 1, 6, 2, 0, 8, None, None, 7, 4]:
        menor_ancestral_comum(raiz, 5, 1) -> 3
        menor_ancestral_comum(raiz, 5, 4) -> 5
        menor_ancestral_comum(raiz, 6, 4) -> 5

Restrições:
    0 <= número de nós <= 10_000
    Todos os valores dos nós na árvore são únicos.
    Quando raiz não é None, p e q existem na árvore.
    Não modifique a árvore recebida.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(n) — uma única passagem bottom-up.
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


def _buscar_lca(no: TreeNode | None, p: int, q: int) -> TreeNode | None:
    if no is None or no.val == p or no.val == q:
        return no

    encontrado_esq = _buscar_lca(no.left, p, q)
    encontrado_dir = _buscar_lca(no.right, p, q)

    if encontrado_esq is not None and encontrado_dir is not None:
        return no
    return encontrado_esq if encontrado_esq is not None else encontrado_dir


def menor_ancestral_comum(raiz: TreeNode | None, p: int, q: int) -> int | None:
    """Retorna o valor do menor ancestral comum de p e q na árvore binária."""

    ancestral = _buscar_lca(raiz, p, q)
    return ancestral.val if ancestral is not None else None
