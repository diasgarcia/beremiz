"""Exercício 08 — Remove Nth Node From End of List (LeetCode 19)

Enunciado:
Dada a cabeça cabeca de uma lista simplesmente encadeada e um inteiro
positivo n (1 <= n <= comprimento da lista), implemente a função
remover_nesimo_do_fim(cabeca, n) que remove o n-ésimo nó a partir do final
da lista em uma única passagem e retorna a cabeça resultante.

Utilize um nó sentinela (dummy head) e dois ponteiros mantendo uma janela
de distância fixa n: avance o ponteiro rápido n passos e depois mova lento
e rápido juntos até o rápido alcançar a cauda.

Exemplos:
    remover_nesimo_do_fim(1 -> 2 -> 3 -> 4 -> 5, 2) -> 1 -> 2 -> 3 -> 5
    remover_nesimo_do_fim(1, 1)                     -> None
    remover_nesimo_do_fim(1 -> 2, 1)                -> 1
    remover_nesimo_do_fim(1 -> 2, 2)                -> 2

Restrições:
    1 <= quantidade de nós <= 50_000
    1 <= n <= quantidade de nós
    Resolva em uma única passagem usando nó sentinela e dois ponteiros.
    Modo fundamentos: proibido converter a lista encadeada para list como
    atalho ou usar bibliotecas externas.

Complexidade esperada:
    Tempo: O(L) — uma única passagem pelos L nós da lista.
    Espaço extra: O(1) — nó sentinela e dois ponteiros auxiliares.
"""

from __future__ import annotations


class ListNode:
    """Nó de uma lista simplesmente encadeada."""

    def __init__(self, val: int = 0, next: ListNode | None = None) -> None:
        self.val = val
        self.next = next


def remover_nesimo_do_fim(cabeca: ListNode | None, n: int) -> ListNode | None:
    """Remove o n-ésimo nó a partir do fim em uma única passagem."""

    sentinela = ListNode(0, cabeca)
    lento: ListNode | None = sentinela
    rapido: ListNode | None = sentinela

    for _ in range(n):
        if rapido is None:
            return cabeca
        rapido = rapido.next

    if rapido is None:
        return cabeca

    while rapido.next is not None:
        assert lento is not None
        lento = lento.next
        rapido = rapido.next

    if lento is not None and lento.next is not None:
        lento.next = lento.next.next
    return sentinela.next
