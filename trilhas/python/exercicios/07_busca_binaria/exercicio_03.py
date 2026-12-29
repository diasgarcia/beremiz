"""Exercício 03 — Search Insert Position (LeetCode 35)

Enunciado (adaptado do LeetCode 35):
Dado um array ordenado de inteiros distintos nums e um valor target, devolva o
índice caso target seja encontrado. Caso contrário, devolva o índice onde ele
estaria se fosse inserido mantendo a ordem crescente (lower bound: a primeira
posição onde nums[i] >= target). Para array vazio, devolva 0. Implemente a
função search_insert(nums, target) em O(log n) sem modificar nums.

Exemplos:
    search_insert([], 5)             -> 0
    search_insert([5], 5)            -> 0
    search_insert([5], 2)            -> 0
    search_insert([5], 7)            -> 1
    search_insert([1, 3, 5, 6], 5)   -> 2
    search_insert([1, 3, 5, 6], 2)   -> 1
    search_insert([1, 3, 5, 6], 7)   -> 4
    search_insert([1, 3, 5, 6], 0)   -> 0

Restrições:
    0 <= len(nums) <= 100_000
    -10**9 <= nums[i], target <= 10**9
    nums está ordenado em ordem crescente sem elementos duplicados.
    Não modifique a lista nums recebida.
    Modo fundamentos: proibido usar busca binária pronta da biblioteca padrão.

Complexidade esperada:
    Tempo: O(log n) — busca binária por limite esquerdo.
    Espaço extra: O(1) — apenas os ponteiros do intervalo.
"""

from __future__ import annotations


def search_insert(nums: list[int], target: int) -> int:
    """Devolve o índice de target ou a posição de inserção mantendo a ordem."""

    esq = 0
    direita = len(nums)

    while esq < direita:
        meio = esq + (direita - esq) // 2
        if nums[meio] < target:
            esq = meio + 1
        else:
            direita = meio

    return esq
