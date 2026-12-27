"""Exercício 11 — Running Sum of 1d Array (LeetCode 1480)

Enunciado (adaptado do LeetCode 1480):
Dado um array de inteiros nums, defina a soma corrente ("running sum") como
running_sum[i] = nums[0] + nums[1] + ... + nums[i]. Implemente a função
running_sum(nums), que devolve uma NOVA lista com a soma corrente de cada
posição. Para lista vazia, devolva []. Percorra a lista com um único laço
manual (for ou while), mantendo um acumulador. Trate a lista recebida como
somente leitura (não modifique a entrada).

Exemplos:
    running_sum([])               -> []
    running_sum([7])              -> [7]
    running_sum([1, 2, 3, 4])     -> [1, 3, 6, 10]
    running_sum([1, 1, 1, 1, 1])  -> [1, 2, 3, 4, 5]
    running_sum([3, 1, 2, 10, 1]) -> [3, 4, 6, 16, 17]
    running_sum([-2, 0, -5])      -> [-2, -2, -7]

Restrições:
    0 <= len(nums) <= 100_000
    -10**9 <= nums[i] <= 10**9
    Não modifique a lista recebida.
    Devolva uma lista nova, construída por você (não a mesma referência).
    running_sum[i] é a soma de nums[0] até nums[i] inclusive (prefixo inclusivo).
    Use um único laço manual (for ou while) com um acumulador.
    Modo fundamentos: proibido sum(), min(), max(), sorted(), map(), filter(),
    reduce(), dict, set, Counter, re, itertools e funções prontas de
    agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista.
    Espaço extra: O(n) — a nova lista de resultado.
"""

from __future__ import annotations


def running_sum(nums: list[int]) -> list[int]:
    """Devolve a soma corrente (prefixo inclusivo) de nums."""

    resultado: list[int] = []
    acumulado: int = 0
    for num in nums:
        acumulado += num
        resultado.append(acumulado)
    return resultado
