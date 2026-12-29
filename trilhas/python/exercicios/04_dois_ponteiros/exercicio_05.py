"""Exercício 05 — Two Sum II - Input Array Is Sorted (LeetCode 167)

Enunciado (adaptado do LeetCode 167):
Dado um array de inteiros numbers ordenado em ordem não-decrescente e um
inteiro target, encontre dois elementos em posições distintas cuja soma seja
igual a target. Implemente a função two_sum(numbers, target), que devolve uma
lista com os dois índices baseados em 1 [indice1, indice2], onde
1 <= indice1 < indice2 <= len(numbers). Se não existir nenhum par válido,
devolva []. A solução deve usar apenas espaço extra constante O(1).

Exemplos:
    two_sum([2, 7, 11, 15], 9)  -> [1, 2]
    two_sum([2, 3, 4], 6)       -> [1, 3]
    two_sum([-1, 0], -1)        -> [1, 2]
    two_sum([1, 2, 3], 10)      -> []
    two_sum([], 0)              -> []

Restrições:
    0 <= len(numbers) <= 200_000
    numbers está ordenado em ordem não-decrescente.
    -10**9 <= numbers[i], target <= 10**9
    Os índices devolvidos são 1-based (primeiro elemento tem índice 1).
    Não use o mesmo elemento duas vezes.
    Não modifique a lista recebida.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — dois ponteiros opostos convergentes.
    Espaço extra: O(1) — sem dicionários ou estruturas auxiliares.
"""

from __future__ import annotations


def two_sum(numbers: list[int], target: int) -> list[int]:
    """Encontra os dois índices 1-based cuja soma equivale a target em lista ordenada."""

    esq = 0
    dir = len(numbers) - 1
    while esq < dir:
        soma = numbers[esq] + numbers[dir]
        if soma == target:
            return [esq + 1, dir + 1]
        if soma < target:
            esq += 1
        else:
            dir -= 1
    return []
