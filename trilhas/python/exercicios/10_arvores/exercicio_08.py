"""Exercício 08 — Diâmetro da Árvore Binária (Bottom-Up)

Enunciado:
Dada a raiz de uma árvore binária, implemente a função diametro_arvore(raiz),
que devolve o comprimento do diâmetro da árvore.
O diâmetro de uma árvore binária é o número de arestas do maior caminho entre
quaisquer dois nós da árvore. Esse caminho pode ou não passar pela raiz.
Calcule altura e diâmetro em uma única passagem bottom-up (pós-ordem) para
evitar recalcular alturas repetidamente. Para árvore vazia ou com apenas um nó,
o diâmetro é 0.

Exemplos:
    diametro_arvore(None) -> 0
    diametro_arvore(TreeNode(1)) -> 0
    Árvore [1, 2] -> 1
    Árvore [1, 2, 3, 4, 5] -> 3 (caminho 4 -> 2 -> 1 -> 3 ou 5 -> 2 -> 1 -> 3)

Restrições:
    0 <= número de nós <= 10_000
    -10**6 <= no.val <= 10**6
    Não modifique a árvore recebida.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(n) — uma única travessia bottom-up.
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


def _altura_e_diametro(no: TreeNode | None) -> tuple[int, int]:
    if no is None:
        return 0, 0

    alt_esq, diam_esq = _altura_e_diametro(no.left)
    alt_dir, diam_dir = _altura_e_diametro(no.right)

    caminho_no = alt_esq + alt_dir
    melhor_sub = diam_esq if diam_esq > diam_dir else diam_dir
    melhor_diam = caminho_no if caminho_no > melhor_sub else melhor_sub
    altura = 1 + (alt_esq if alt_esq > alt_dir else alt_dir)
    return altura, melhor_diam


def diametro_arvore(raiz: TreeNode | None) -> int:
    """Retorna o maior número de arestas entre quaisquer dois nós da árvore."""

    _, diametro = _altura_e_diametro(raiz)
    return diametro
