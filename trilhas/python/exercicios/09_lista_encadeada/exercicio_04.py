"""Exercício 04 — Reverse Linked List (LeetCode 206)

Enunciado:
Dada a cabeça cabeca de uma lista simplesmente encadeada, implemente a
função inverter_lista(cabeca) que inverte a direção de todos os ponteiros
in-place e retorna a nova cabeça da lista invertida.

Utilize o padrão clássico de três ponteiros (anterior, atual e proximo) sem
alocar novos nós e sem perder referências durante a reconexão.

Exemplos:
    inverter_lista(None)                  -> None
    inverter_lista(1)                     -> 1
    inverter_lista(1 -> 2)                -> 2 -> 1
    inverter_lista(1 -> 2 -> 3 -> 4 -> 5) -> 5 -> 4 -> 3 -> 2 -> 1

Restrições:
    0 <= quantidade de nós <= 50_000
    -10**6 <= no.val <= 10**6
    Inverta os próprios nós in-place (reutilizando as instâncias originais).
    Modo fundamentos: proibido converter a lista encadeada para list como
    atalho ou usar bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada nó é visitado exatamente uma vez.
    Espaço extra: O(1) — apenas três referências auxiliares.
"""

from __future__ import annotations


class ListNode:
    """Nó de uma lista simplesmente encadeada."""

    def __init__(self, val: int = 0, next: ListNode | None = None) -> None:
        self.val = val
        self.next = next


def inverter_lista(cabeca: ListNode | None) -> ListNode | None:
    """Inverte uma lista simplesmente encadeada in-place em O(1) espaço."""

    anterior: ListNode | None = None
    atual = cabeca
    while atual is not None:
        proximo = atual.next
        atual.next = anterior
        anterior = atual
        atual = proximo
    return anterior
