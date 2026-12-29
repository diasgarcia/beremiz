"""Exercício 03 — Contains Duplicate (LeetCode 217)

Enunciado (adaptado do LeetCode 217):
Dado um array de inteiros nums, devolva True se algum valor aparecer pelo
menos duas vezes no array, e False se todos os elementos forem distintos.
Percorra nums uma única vez mantendo um set de elementos já vistos e use
retorno antecipado assim que encontrar a primeira repetição. Não ordene nem
modifique a lista recebida.

Exemplos:
    contains_duplicate([1, 2, 3, 1])                   -> True
    contains_duplicate([1, 2, 3, 4])                   -> False
    contains_duplicate([1, 1, 1, 3, 3, 4, 3, 2, 4, 2]) -> True
    contains_duplicate([])                             -> False
    contains_duplicate([99])                           -> False

Restrições:
    0 <= len(nums) <= 100_000
    -10**9 <= nums[i] <= 10**9
    Não modifique a lista recebida.
    Modo fundamentos: use set com retorno antecipado; proibido sorted(),
    .sort() e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) no pior caso (quando não há duplicados).
    Espaço extra: O(n) — conjunto de elementos vistos.
"""

from __future__ import annotations


def contains_duplicate(nums: list[int]) -> bool:
    """Devolve True se algum inteiro aparecer mais de uma vez em nums."""

    vistos: set[int] = set()
    for num in nums:
        if num in vistos:
            return True
        vistos.add(num)
    return False
