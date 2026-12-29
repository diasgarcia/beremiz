"""Exercício 12 — Subarray Sum Equals K (LeetCode 560)

Enunciado (adaptado do LeetCode 560):
Dado um array de inteiros nums e um inteiro k, devolva o número total de
subarrays contínuos não vazios cuja soma seja igual a k.
Um subarray é uma sequência contígua de elementos dentro do array. Os valores
em nums podem ser positivos, negativos ou zero.
Resolva em O(n) combinando soma de prefixo acumulada com um dicionário de
frequências inicializado com {0: 1}: a cada elemento, some em total quantas
vezes (soma_atual - k) já apareceu como soma de prefixo anterior, e então
registre a nova ocorrência de soma_atual no dicionário.

Exemplos:
    subarray_sum([1, 1, 1], 2)    -> 2
    subarray_sum([1, 2, 3], 3)    -> 2
    subarray_sum([0, 0, 0], 0)    -> 6
    subarray_sum([1, -1, 0], 0)   -> 3
    subarray_sum([], 0)           -> 0

Restrições:
    0 <= len(nums) <= 100_000
    -10**6 <= nums[i] <= 10**6
    -10**9 <= k <= 10**9
    Não modifique a lista recebida.
    Modo fundamentos: use soma de prefixo + dict nativo ({0: 1}); proibido
    força bruta O(n²), sorted(), .sort(), collections.Counter,
    collections.defaultdict e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) médio — uma passagem com consulta e atualização O(1).
    Espaço extra: O(n) — frequências das somas de prefixo distintas.
"""

from __future__ import annotations


def subarray_sum(nums: list[int], k: int) -> int:
    """Conta quantos subarrays contínuos não vazios de nums somam k."""

    frequencias: dict[int, int] = {0: 1}
    soma_atual: int = 0
    total: int = 0
    for num in nums:
        soma_atual += num
        total += frequencias.get(soma_atual - k, 0)
        frequencias[soma_atual] = frequencias.get(soma_atual, 0) + 1
    return total
