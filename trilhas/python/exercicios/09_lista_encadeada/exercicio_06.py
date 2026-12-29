"""Exercício 06 — Encontrar o Nó do Meio (Lento e Rápido)

Enunciado:
Dada a cabeça cabeca de uma lista simplesmente encadeada, implemente a
função encontrar_no_do_meio(cabeca) que retorna o nó central da lista em
uma única passagem usando dois ponteiros em velocidades diferentes (lento
avança 1 passo, rápido avança 2 passos).

Quando a lista tiver comprimento par, existem dois nós centrais: retorne o
segundo deles (mesma convenção do LeetCode 876). Para lista vazia, retorne
None.

Exemplos:
    encontrar_no_do_meio(None)                    -> None
    encontrar_no_do_meio(1)                       -> nó 1
    encontrar_no_do_meio(1 -> 2)                  -> nó 2
    encontrar_no_do_meio(1 -> 2 -> 3 -> 4 -> 5)   -> nó 3
    encontrar_no_do_meio(1 -> 2 -> 3 -> 4 -> 5 -> 6) -> nó 4

Restrições:
    0 <= quantidade de nós <= 50_000
    Retorne a referência para o próprio nó original da lista.
    Modo fundamentos: percorra em uma única passagem sem converter para
    list e sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passagem com ponteiro lento e rápido.
    Espaço extra: O(1) — apenas dois ponteiros.
"""

from __future__ import annotations


class ListNode:
    """Nó de uma lista simplesmente encadeada."""

    def __init__(self, val: int = 0, next: ListNode | None = None) -> None:
        self.val = val
        self.next = next


def encontrar_no_do_meio(cabeca: ListNode | None) -> ListNode | None:
    """Retorna o nó do meio (ou o segundo do meio em tamanho par) em 1 passada."""

    lento = cabeca
    rapido = cabeca
    while rapido is not None and rapido.next is not None:
        assert lento is not None
        lento = lento.next
        rapido = rapido.next.next
    return lento
