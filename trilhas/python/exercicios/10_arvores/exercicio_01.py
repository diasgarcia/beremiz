"""Exercício 01 — Três Ordens do Percurso DFS

Enunciado:
Dada a raiz de uma árvore binária representada por nós TreeNode, implemente a
função percursos_dfs(raiz), que devolve um dicionário com as três ordens
clássicas de percurso em profundidade:
  - "pre": pré-ordem (nó, esquerda, direita);
  - "em": em-ordem (esquerda, nó, direita), implementada de forma iterativa
    com pilha explícita;
  - "pos": pós-ordem (esquerda, direita, nó).
Para árvore vazia (raiz is None), todas as três listas devem ser vazias.

Exemplos:
    percursos_dfs(None)
        -> {"pre": [], "em": [], "pos": []}
    percursos_dfs(TreeNode(7))
        -> {"pre": [7], "em": [7], "pos": [7]}
    Árvore [1, 2, 3, 4, 5]:
        -> {"pre": [1, 2, 4, 5, 3], "em": [4, 2, 5, 1, 3], "pos": [4, 5, 2, 3, 1]}

Restrições:
    0 <= número de nós <= 10_000
    -10**6 <= no.val <= 10**6
    Não modifique a árvore recebida.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(n) — cada nó é visitado uma única vez por percurso.
    Espaço extra: O(h) na pilha de recursão/pilha explícita + O(n) na saída.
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


def _em_ordem_iterativo(raiz: TreeNode | None) -> list[int]:
    saida: list[int] = []
    pilha: list[TreeNode] = []
    atual = raiz

    while atual is not None or pilha:
        while atual is not None:
            pilha.append(atual)
            atual = atual.left
        atual = pilha.pop()
        saida.append(atual.val)
        atual = atual.right

    return saida


def _pre_e_pos_ordem(
    no: TreeNode | None,
    pre: list[int],
    pos: list[int],
) -> None:
    if no is None:
        return
    pre.append(no.val)
    _pre_e_pos_ordem(no.left, pre, pos)
    _pre_e_pos_ordem(no.right, pre, pos)
    pos.append(no.val)


def percursos_dfs(raiz: TreeNode | None) -> dict[str, list[int]]:
    """Retorna os percursos DFS em pré-ordem, em-ordem e pós-ordem."""

    pre: list[int] = []
    pos: list[int] = []
    _pre_e_pos_ordem(raiz, pre, pos)
    return {
        "pre": pre,
        "em": _em_ordem_iterativo(raiz),
        "pos": pos,
    }
