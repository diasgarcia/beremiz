"""Exercício 01 — Percurso Seguro: Contar e Somar Nós

Enunciado:
Dada a cabeça cabeca de uma lista simplesmente encadeada de inteiros (ou
None quando a lista estiver vazia), implemente a função
contar_e_somar_nos(cabeca) que percorre todos os nós exatamente uma vez e
retorna uma tupla (quantidade, soma).

Exemplos:
    contar_e_somar_nos(None)             -> (0, 0)
    contar_e_somar_nos(7)                -> (1, 7)
    contar_e_somar_nos(10 -> 20 -> 30)   -> (3, 60)
    contar_e_somar_nos(-5 -> 0 -> 5)     -> (3, 0)

Restrições:
    0 <= quantidade de nós <= 100_000
    -10**6 <= no.val <= 10**6
    Não modifique a lista encadeada.
    Modo fundamentos: percorra os nós diretamente via .next; proibido
    converter a lista encadeada para list como atalho ou usar bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(n) — uma única passagem pela lista.
    Espaço extra: O(1) — apenas acumuladores e cursor atual.
"""

from __future__ import annotations


class ListNode:
    """Nó de uma lista simplesmente encadeada."""

    def __init__(self, val: int = 0, next: ListNode | None = None) -> None:
        self.val = val
        self.next = next


def contar_e_somar_nos(cabeca: ListNode | None) -> tuple[int, int]:
    """Percorre a lista encadeada retornando (quantidade_de_nos, soma_valores)."""

    quantidade = 0
    soma = 0
    atual = cabeca
    while atual is not None:
        quantidade += 1
        soma += atual.val
        atual = atual.next
    return quantidade, soma
