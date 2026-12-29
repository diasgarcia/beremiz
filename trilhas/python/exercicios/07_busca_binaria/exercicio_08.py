"""Exercício 08 — Search in Rotated Sorted Array (LeetCode 33)

Enunciado (adaptado do LeetCode 33):
Um array de inteiros distintos nums, originalmente ordenado em ordem crescente,
pode ter sido rotacionado em um índice pivô desconhecido (por exemplo,
[0, 1, 2, 4, 5, 6, 7] rotacionado no índice 3 vira [4, 5, 6, 7, 0, 1, 2]).
Dado esse array nums e um inteiro target, implemente a função
search_rotated(nums, target), que devolve o índice de target em nums caso ele
exista, ou -1 caso contrário. O algoritmo deve rodar em O(log n) identificando
a cada passo qual metade está ordenada para descartar a outra. Trate a lista
recebida como somente leitura.

Exemplos:
    search_rotated([], 0)                    -> -1
    search_rotated([1], 0)                   -> -1
    search_rotated([1], 1)                   -> 0
    search_rotated([4, 5, 6, 7, 0, 1, 2], 0) -> 4
    search_rotated([4, 5, 6, 7, 0, 1, 2], 3) -> -1
    search_rotated([3, 1], 1)                -> 1

Restrições:
    0 <= len(nums) <= 100_000
    -10**9 <= nums[i], target <= 10**9
    Todos os elementos de nums são distintos.
    Não modifique a lista nums recebida.
    Modo fundamentos: proibido usar busca binária pronta da biblioteca padrão.

Complexidade esperada:
    Tempo: O(log n) — descarte de metade do intervalo a cada iteração.
    Espaço extra: O(1) — apenas ponteiros de intervalo.
"""

from __future__ import annotations


def search_rotated(nums: list[int], target: int) -> int:
    """Busca target em array ordenado rotacionado sem duplicados em O(log n)."""

    esq = 0
    direita = len(nums) - 1

    while esq <= direita:
        meio = esq + (direita - esq) // 2
        if nums[meio] == target:
            return meio
        if nums[esq] <= nums[meio]:
            if nums[esq] <= target < nums[meio]:
                direita = meio - 1
            else:
                esq = meio + 1
        else:
            if nums[meio] < target <= nums[direita]:
                esq = meio + 1
            else:
                direita = meio - 1

    return -1
