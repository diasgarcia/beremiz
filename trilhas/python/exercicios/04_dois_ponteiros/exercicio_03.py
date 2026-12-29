"""Exercício 03 — Move Zeroes (LeetCode 283)

Enunciado (adaptado do LeetCode 283):
Dado um array de inteiros nums, mova todos os valores 0 para o final da lista
preservando a ordem relativa dos elementos diferentes de zero. A operação deve
ser feita in-place, modificando diretamente a lista nums sem fazer cópia do
array. Implemente a função move_zeroes(nums), que não devolve valor (None).

Exemplos:
    nums = [0, 1, 0, 3, 12] -> nums torna-se [1, 3, 12, 0, 0]
    nums = [0]              -> nums torna-se [0]
    nums = []               -> nums torna-se []
    nums = [1, 2, 3]        -> nums torna-se [1, 2, 3]
    nums = [0, 0, 5, 0]     -> nums torna-se [5, 0, 0, 0]

Restrições:
    0 <= len(nums) <= 200_000
    -10**9 <= nums[i] <= 10**9
    Modifique nums in-place e devolva None.
    Preserve a ordem relativa dos elementos não-nulos.
    Não aloque outra lista do tamanho da entrada; use espaço extra O(1).
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma passagem com ponteiro de escrita e leitura.
    Espaço extra: O(1) — trocas feitas na própria lista.
"""

from __future__ import annotations


def move_zeroes(nums: list[int]) -> None:
    """Move todos os zeros de nums para o final in-place mantendo a ordem relativa."""

    escrita = 0
    for leitura in range(len(nums)):
        if nums[leitura] != 0:
            if escrita != leitura:
                nums[escrita], nums[leitura] = nums[leitura], nums[escrita]
            escrita += 1
