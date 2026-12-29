"""Exercício 04 — Minimum Size Subarray Sum (LeetCode 209)

Enunciado (adaptado do LeetCode 209):
Dados um inteiro positivo target e uma lista de inteiros positivos nums,
encontre o MENOR comprimento de um subarray contíguo cuja soma seja maior ou
igual a target. Implemente a função min_subarray_len(target, nums), que
devolve esse comprimento mínimo, ou 0 se nenhum subarray atingir target.
Expanda a janela pela direita e encolha pela esquerda enquanto a soma
continuar >= target, atualizando a menor largura antes de remover o elemento
esquerdo. Não modifique a lista recebida.

Exemplos:
    min_subarray_len(7, [2, 3, 1, 2, 4, 3])     -> 2
    min_subarray_len(4, [1, 4, 4])              -> 1
    min_subarray_len(11, [1, 1, 1, 1, 1, 1])    -> 0
    min_subarray_len(5, [])                     -> 0
    min_subarray_len(15, [1, 2, 3, 4, 5])       -> 5

Restrições:
    0 <= len(nums) <= 200_000
    1 <= nums[i] <= 10**9
    1 <= target <= 10**15
    Não modifique a lista recebida.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada elemento entra e sai da janela no máximo uma vez.
    Espaço extra: O(1) — apenas ponteiros, soma acumulada e menor largura.
"""

from __future__ import annotations


def min_subarray_len(target: int, nums: list[int]) -> int:
    """Encontra o menor comprimento de subarray contíguo com soma >= target."""

    esq = 0
    soma = 0
    sentinela = len(nums) + 1
    melhor = sentinela
    for dir in range(len(nums)):
        soma += nums[dir]
        while soma >= target:
            tamanho = dir - esq + 1
            if tamanho < melhor:
                melhor = tamanho
            soma -= nums[esq]
            esq += 1
    return 0 if melhor == sentinela else melhor
