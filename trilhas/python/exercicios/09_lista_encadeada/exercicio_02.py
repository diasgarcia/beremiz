"""Exercício 02 — Remover Todos os Nós com Valor Alvo (Sentinela)

Enunciado:
Dada a cabeça cabeca de uma lista simplesmente encadeada e um inteiro alvo,
implemente a função remover_todos_com_valor(cabeca, alvo) que remove todos
os nós cujo valor seja igual a alvo e retorna a nova cabeça da lista.

Use um nó sentinela (dummy head) apontando para cabeca para tratar
uniformemente remoções na cabeça, no meio, na cauda e em sequências de nós
consecutivos iguais a alvo, preservando os nós remanescentes originais.

Exemplos:
    remover_todos_com_valor(None, 1)                   -> None
    remover_todos_com_valor(1 -> 2 -> 6 -> 3 -> 6, 6)  -> 1 -> 2 -> 3
    remover_todos_com_valor(7 -> 7 -> 7, 7)            -> None
    remover_todos_com_valor(1 -> 2 -> 3, 1)            -> 2 -> 3

Restrições:
    0 <= quantidade de nós <= 50_000
    -10**6 <= no.val, alvo <= 10**6
    Reconecte os ponteiros diretamente nos nós existentes.
    Modo fundamentos: proibido converter a lista encadeada para list como
    atalho ou usar bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passagem pelos nós.
    Espaço extra: O(1) — apenas um nó sentinela e um cursor.
"""

from __future__ import annotations


class ListNode:
    """Nó de uma lista simplesmente encadeada."""

    def __init__(self, val: int = 0, next: ListNode | None = None) -> None:
        self.val = val
        self.next = next


def remover_todos_com_valor(cabeca: ListNode | None, alvo: int) -> ListNode | None:
    """Remove todos os nós com val == alvo usando nó sentinela."""

    sentinela = ListNode(0, cabeca)
    atual = sentinela
    while atual.next is not None:
        if atual.next.val == alvo:
            atual.next = atual.next.next
        else:
            atual = atual.next
    return sentinela.next
