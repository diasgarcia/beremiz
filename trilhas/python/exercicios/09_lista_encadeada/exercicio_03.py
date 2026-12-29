"""Exercício 03 — Inserir Nó em Lista Encadeada Ordenada

Enunciado:
Dada a cabeça cabeca de uma lista simplesmente encadeada ordenada em ordem
não decrescente e um inteiro valor, implemente a função
inserir_em_lista_ordenada(cabeca, valor) que insere um novo ListNode(valor)
na posição correta mantendo a ordenação e retorna a nova cabeça.

Use um nó sentinela (dummy head) para eliminar casos especiais quando a
lista estiver vazia ou quando valor for menor ou igual à cabeça atual.

Exemplos:
    inserir_em_lista_ordenada(None, 5)           -> 5
    inserir_em_lista_ordenada(2 -> 4 -> 6, 1)    -> 1 -> 2 -> 4 -> 6
    inserir_em_lista_ordenada(2 -> 4 -> 6, 5)    -> 2 -> 4 -> 5 -> 6
    inserir_em_lista_ordenada(2 -> 4 -> 6, 9)    -> 2 -> 4 -> 6 -> 9
    inserir_em_lista_ordenada(2 -> 4 -> 6, 4)    -> 2 -> 4 -> 4 -> 6

Restrições:
    0 <= quantidade de nós <= 50_000
    -10**6 <= no.val, valor <= 10**6
    A lista de entrada está em ordem não decrescente.
    Modo fundamentos: proibido converter a lista encadeada para list como
    atalho ou usar bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) no pior caso (inserção na cauda).
    Espaço extra: O(1) — apenas o novo nó e o nó sentinela.
"""

from __future__ import annotations


class ListNode:
    """Nó de uma lista simplesmente encadeada."""

    def __init__(self, val: int = 0, next: ListNode | None = None) -> None:
        self.val = val
        self.next = next


def inserir_em_lista_ordenada(cabeca: ListNode | None, valor: int) -> ListNode:
    """Insere um novo nó com valor mantendo a lista encadeada ordenada."""

    sentinela = ListNode(0, cabeca)
    atual = sentinela
    while atual.next is not None and atual.next.val < valor:
        atual = atual.next
    atual.next = ListNode(valor, atual.next)
    assert sentinela.next is not None
    return sentinela.next
