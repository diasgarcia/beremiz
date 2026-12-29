"""Exercício 05 — Find First and Last Position of Element in Sorted Array (LeetCode 34)

Enunciado (adaptado do LeetCode 34):
Dado um array de inteiros nums ordenado em ordem não decrescente e um inteiro
target, encontre a primeira e a última posição em que target aparece em nums.
Devolva uma lista [inicio, fim]. Se target não estiver presente em nums,
devolva [-1, -1]. O algoritmo deve rodar em tempo O(log n). Trate a lista
recebida como somente leitura.

Exemplos:
    search_range([], 0)                     -> [-1, -1]
    search_range([5], 5)                    -> [0, 0]
    search_range([5, 7, 7, 8, 8, 10], 8)    -> [3, 4]
    search_range([5, 7, 7, 8, 8, 10], 6)    -> [-1, -1]
    search_range([2, 2, 2, 2], 2)           -> [0, 3]

Restrições:
    0 <= len(nums) <= 100_000
    -10**9 <= nums[i], target <= 10**9
    nums está ordenado em ordem não decrescente.
    Não modifique a lista nums recebida.
    Modo fundamentos: proibido usar busca binária pronta da biblioteca padrão.

Complexidade esperada:
    Tempo: O(log n) — busca do limite esquerdo e do limite direito.
    Espaço extra: O(1) — apenas ponteiros auxiliares.
"""

from __future__ import annotations


def _buscar_fronteira(nums: list[int], target: int, incluir_iguais: bool) -> int:
    esq = 0
    direita = len(nums)

    while esq < direita:
        meio = esq + (direita - esq) // 2
        if nums[meio] < target or (incluir_iguais and nums[meio] == target):
            esq = meio + 1
        else:
            direita = meio

    return esq


def search_range(nums: list[int], target: int) -> list[int]:
    """Devolve [primeira_pos, ultima_pos] de target em nums, ou [-1, -1]."""

    inicio = _buscar_fronteira(nums, target, False)
    if inicio == len(nums) or nums[inicio] != target:
        return [-1, -1]
    fim = _buscar_fronteira(nums, target, True) - 1
    return [inicio, fim]
