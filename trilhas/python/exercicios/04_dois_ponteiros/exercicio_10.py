"""Exercício 10 — 3Sum (LeetCode 15)

Enunciado (adaptado do LeetCode 15):
Dado um array de inteiros nums, encontre todas as triplas únicas [a, b, c]
formadas por elementos em índices distintos (i != j, i != k, j != k) tais que
a + b + c == 0. Implemente a função three_sum(nums), que devolve a lista de
triplas em ordem lexicográfica, com cada tripla em ordem não-decrescente e sem
repetições. Resolva ordenando uma cópia de nums, fixando cada elemento e
aplicando dois ponteiros no sufixo enquanto pula duplicados. Não modifique a
lista recebida.

Exemplos:
    three_sum([])                         -> []
    three_sum([0, 1, 1])                  -> []
    three_sum([0, 0, 0])                  -> [[0, 0, 0]]
    three_sum([-1, 0, 1, 2, -1, -4])      -> [[-1, -1, 2], [-1, 0, 1]]
    three_sum([-2, 0, 0, 2, 2])           -> [[-2, 0, 2]]

Restrições:
    0 <= len(nums) <= 3_000
    -10**5 <= nums[i] <= 10**5
    Não modifique a lista nums recebida como entrada.
    A saída não pode conter triplas duplicadas.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n^2) — ordenação O(n log n) seguida de 2-Sum para cada pivô fixado.
    Espaço extra: O(n) — cópia ordenada de nums (além da saída).
"""

from __future__ import annotations


def _coletar_pares_complementares(
    ordenados: list[int],
    inicio: int,
    primeiro: int,
    saida: list[list[int]],
) -> None:
    """Aplica dois ponteiros no sufixo [inicio..] para encontrar pares que somam -primeiro."""

    esq = inicio
    dir = len(ordenados) - 1
    alvo = -primeiro
    while esq < dir:
        soma = ordenados[esq] + ordenados[dir]
        if soma == alvo:
            saida.append([primeiro, ordenados[esq], ordenados[dir]])
            esq += 1
            dir -= 1
            while esq < dir and ordenados[esq] == ordenados[esq - 1]:
                esq += 1
        elif soma < alvo:
            esq += 1
        else:
            dir -= 1


def three_sum(nums: list[int]) -> list[list[int]]:
    """Devolve todas as triplas únicas de nums que somam zero em O(n^2)."""

    ordenados = sorted(nums)
    n = len(ordenados)
    triplas: list[list[int]] = []
    for i in range(n - 2):
        primeiro = ordenados[i]
        if primeiro > 0:
            break
        if i > 0 and primeiro == ordenados[i - 1]:
            continue
        _coletar_pares_complementares(ordenados, i + 1, primeiro, triplas)
    return triplas
