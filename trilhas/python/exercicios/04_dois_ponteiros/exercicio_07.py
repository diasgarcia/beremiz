"""Exercício 07 — Pares Únicos na Estrada Ordenada

Enunciado:
Dada uma lista de inteiros nums já ordenada em ordem não-decrescente e um
valor alvo, implemente a função pares_unicos_soma(nums, alvo), que devolve
todos os pares únicos [x, y] (com x <= y) de elementos em posições distintas
cuja soma é igual a alvo, ordenados pelo primeiro elemento. A saída não deve
conter pares duplicados, mesmo quando nums possui elementos repetidos. Resolva
pulando duplicados diretamente com dois ponteiros, sem usar set ou dict extra.

Exemplos:
    pares_unicos_soma([], 5)                      -> []
    pares_unicos_soma([2, 2, 2, 2], 4)            -> [[2, 2]]
    pares_unicos_soma([1, 1, 2, 3, 4, 4], 5)      -> [[1, 4], [2, 3]]
    pares_unicos_soma([-3, -2, -1, 0, 1, 2, 3], 0) -> [[-3, 3], [-2, 2], [-1, 1]]
    pares_unicos_soma([1, 2, 3], 10)              -> []

Restrições:
    0 <= len(nums) <= 200_000
    nums está ordenada em ordem não-decrescente.
    -10**9 <= nums[i], alvo <= 10**9
    Não modifique a lista recebida.
    Não use set ou dict para deduplicar; avance os ponteiros pulando duplicados.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — dois ponteiros percorrem a lista uma única vez.
    Espaço extra: O(1) auxiliar (além da lista de pares devolvida).
"""

from __future__ import annotations


def pares_unicos_soma(nums: list[int], alvo: int) -> list[list[int]]:
    """Encontra todos os pares únicos que somam alvo em lista ordenada sem usar set."""

    esq = 0
    dir = len(nums) - 1
    pares: list[list[int]] = []
    while esq < dir:
        soma = nums[esq] + nums[dir]
        if soma == alvo:
            pares.append([nums[esq], nums[dir]])
            esq += 1
            dir -= 1
            while esq < dir and nums[esq] == nums[esq - 1]:
                esq += 1
        elif soma < alvo:
            esq += 1
        else:
            dir -= 1
    return pares
