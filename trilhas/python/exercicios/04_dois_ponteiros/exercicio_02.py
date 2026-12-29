"""Exercício 02 — A Caravana Compactada

Enunciado:
Você recebe uma lista de inteiros nums e um valor alvo. Implemente a função
remover_ocorrencias_in_place(nums, alvo), que compacta todos os elementos
diferentes de alvo no início da própria lista nums (in-place), preservando a
ordem relativa original dos elementos mantidos, e devolve k — a quantidade de
elementos diferentes de alvo. Os valores armazenados em nums[k:] após a
chamada são irrelevantes. Utilize um ponteiro lento de escrita e um ponteiro
rápido de leitura sem alocar listas auxiliares.

Exemplos:
    nums = [3, 2, 2, 3], alvo = 3        -> retorna 2, nums[:2] == [2, 2]
    nums = [0, 1, 2, 2, 3, 0, 4], alvo=2 -> retorna 5, nums[:5] == [0, 1, 3, 0, 4]
    nums = [], alvo = 1                  -> retorna 0, nums[:0] == []
    nums = [5, 5, 5], alvo = 5           -> retorna 0, nums[:0] == []
    nums = [1, 2, 3], alvo = 9           -> retorna 3, nums[:3] == [1, 2, 3]

Restrições:
    0 <= len(nums) <= 200_000
    -10**9 <= nums[i], alvo <= 10**9
    Modifique nums in-place sem criar uma nova lista de saída.
    Preserve a ordem relativa dos elementos diferentes de alvo em nums[:k].
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passagem com ponteiro de leitura e escrita.
    Espaço extra: O(1) — operação estritamente in-place.
"""

from __future__ import annotations


def remover_ocorrencias_in_place(nums: list[int], alvo: int) -> int:
    """Compacta elementos diferentes de alvo em nums[:k] e devolve k."""

    escrita = 0
    for leitura in range(len(nums)):
        if nums[leitura] != alvo:
            nums[escrita] = nums[leitura]
            escrita += 1
    return escrita
