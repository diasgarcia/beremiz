"""Exercício 07 — Linked List Cycle (LeetCode 141)

Enunciado:
Dada a cabeça cabeca de uma lista simplesmente encadeada, implemente a
função possui_ciclo(cabeca) que retorna True se existir algum ciclo na
lista (algum nó que possa ser alcançado novamente seguindo ponteiros .next)
e False caso contrário.

Utilize o algoritmo da tartaruga e lebre de Floyd (ponteiro lento avançando
1 passo e ponteiro rápido avançando 2 passos), comparando identidade de nós
com o operador is em espaço O(1).

Exemplos:
    possui_ciclo(None)                        -> False
    possui_ciclo(1 -> None)                   -> False
    possui_ciclo(1 -> [volta para 1])         -> True
    possui_ciclo(3 -> 2 -> 0 -> -4 -> [2])    -> True
    possui_ciclo(1 -> 2 -> 3 -> None)         -> False

Restrições:
    0 <= quantidade de nós <= 50_000
    -10**5 <= no.val <= 10**5
    Não modifique os nós nem os ponteiros da lista.
    Modo fundamentos: use Floyd em O(1) de espaço; proibido converter para
    list, armazenar todos os nós em set ou usar bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — no máximo linear no número de nós.
    Espaço extra: O(1) — apenas dois ponteiros (lento e rápido).
"""

from __future__ import annotations


class ListNode:
    """Nó de uma lista simplesmente encadeada."""

    def __init__(self, val: int = 0, next: ListNode | None = None) -> None:
        self.val = val
        self.next = next


def possui_ciclo(cabeca: ListNode | None) -> bool:
    """Detecta ciclo em uma lista encadeada via algoritmo de Floyd."""

    lento = cabeca
    rapido = cabeca
    while rapido is not None and rapido.next is not None:
        assert lento is not None
        lento = lento.next
        rapido = rapido.next.next
        if lento is rapido:
            return True
    return False
