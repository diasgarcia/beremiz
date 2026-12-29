"""Exercício 05 — Merge Two Sorted Lists (LeetCode 21)

Enunciado:
Dadas as cabeças lista1 e lista2 de duas listas simplesmente encadeadas
ordenadas em ordem não decrescente, implemente a função
mesclar_listas_ordenadas(lista1, lista2) que reconecta os nós originais das
duas listas em uma única lista ordenada e retorna sua cabeça.

Utilize um nó sentinela (dummy head) e um ponteiro cauda para encadear os
nós em ordem sem criar cópias dos nós existentes.

Exemplos:
    mesclar_listas_ordenadas(None, None)                       -> None
    mesclar_listas_ordenadas(None, 0)                          -> 0
    mesclar_listas_ordenadas(1 -> 2 -> 4, 1 -> 3 -> 4)         -> 1 -> 1 -> 2 -> 3 -> 4 -> 4
    mesclar_listas_ordenadas(1 -> 5, 2 -> 3 -> 4)              -> 1 -> 2 -> 3 -> 4 -> 5

Restrições:
    0 <= quantidade de nós em cada lista <= 25_000
    -10**6 <= no.val <= 10**6
    Reutilize os nós originais de lista1 e lista2.
    Modo fundamentos: proibido converter as listas encadeadas para list como
    atalho ou usar bibliotecas externas.

Complexidade esperada:
    Tempo: O(n + m) — cada nó é visitado no máximo uma vez.
    Espaço extra: O(1) — apenas um nó sentinela e ponteiros auxiliares.
"""

from __future__ import annotations


class ListNode:
    """Nó de uma lista simplesmente encadeada."""

    def __init__(self, val: int = 0, next: ListNode | None = None) -> None:
        self.val = val
        self.next = next


def mesclar_listas_ordenadas(
    lista1: ListNode | None,
    lista2: ListNode | None,
) -> ListNode | None:
    """Mescla duas listas encadeadas ordenadas reutilizando os nós originais."""

    sentinela = ListNode()
    cauda = sentinela
    while lista1 is not None and lista2 is not None:
        if lista1.val <= lista2.val:
            cauda.next = lista1
            lista1 = lista1.next
        else:
            cauda.next = lista2
            lista2 = lista2.next
        cauda = cauda.next
    cauda.next = lista1 if lista1 is not None else lista2
    return sentinela.next
