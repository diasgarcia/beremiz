"""Exercício 09 — Palíndromo em Lista Encadeada em Espaço O(1)

Enunciado:
Dada a cabeça cabeca de uma lista simplesmente encadeada, implemente a
função eh_palindromo_lista(cabeca) que verifica se a sequência de valores
forma um palíndromo usando O(n) de tempo e O(1) de espaço extra.

Combine as técnicas do módulo:
  1. Encontre o final da primeira metade usando ponteiro lento e rápido;
  2. Inverta a segunda metade in-place;
  3. Compare as duas metades nó a nó;
  4. Restaure a segunda metade invertendo-a novamente para devolver a lista
     original intacta.

Exemplos:
    eh_palindromo_lista(None)                -> True
    eh_palindromo_lista(7)                   -> True
    eh_palindromo_lista(1 -> 2 -> 2 -> 1)    -> True
    eh_palindromo_lista(1 -> 2 -> 3 -> 2 -> 1) -> True
    eh_palindromo_lista(1 -> 2)              -> False

Restrições:
    0 <= quantidade de nós <= 50_000
    -10**5 <= no.val <= 10**5
    Restaure a lista original antes de retornar.
    Modo fundamentos: proibido converter a lista encadeada para list como
    atalho ou usar bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — percurso do meio + inversão + comparação + restauração.
    Espaço extra: O(1) — apenas ponteiros auxiliares.
"""

from __future__ import annotations


class ListNode:
    """Nó de uma lista simplesmente encadeada."""

    def __init__(self, val: int = 0, next: ListNode | None = None) -> None:
        self.val = val
        self.next = next


def _fim_primeira_metade(cabeca: ListNode) -> ListNode:
    """Retorna o último nó da primeira metade usando lento e rápido."""

    lento = cabeca
    rapido = cabeca
    while rapido.next is not None and rapido.next.next is not None:
        assert lento.next is not None
        lento = lento.next
        rapido = rapido.next.next
    return lento


def _inverter(cabeca: ListNode | None) -> ListNode | None:
    """Inverte uma sublista in-place retornando sua nova cabeça."""

    anterior: ListNode | None = None
    atual = cabeca
    while atual is not None:
        proximo = atual.next
        atual.next = anterior
        anterior = atual
        atual = proximo
    return anterior


def eh_palindromo_lista(cabeca: ListNode | None) -> bool:
    """Verifica se a lista encadeada é palíndromo em O(1) de espaço extra."""

    if cabeca is None or cabeca.next is None:
        return True

    fim_primeira = _fim_primeira_metade(cabeca)
    segunda_invertida = _inverter(fim_primeira.next)

    p1: ListNode | None = cabeca
    p2 = segunda_invertida
    palindromo = True
    while p2 is not None:
        assert p1 is not None
        if p1.val != p2.val:
            palindromo = False
            break
        p1 = p1.next
        p2 = p2.next

    fim_primeira.next = _inverter(segunda_invertida)
    return palindromo
