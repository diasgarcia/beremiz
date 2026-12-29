"""Exercício 01 — A Moldura de Soma Máxima

Enunciado:
Você recebe uma lista de inteiros nums e um inteiro k representando a largura
de uma moldura fixa. Implemente a função maior_soma_janela_fixa(nums, k), que
devolve a maior soma possível de qualquer subarray contíguo de tamanho exato k.
Se k <= 0 ou k > len(nums) (incluindo lista vazia), devolva None. Em vez de
recalcular a soma de cada janela do zero, atualize-a em O(1) a cada passo
somando o elemento que entra pela direita e subtraindo o elemento que sai pela
esquerda. Não modifique a lista recebida.

Exemplos:
    maior_soma_janela_fixa([], 3)                  -> None
    maior_soma_janela_fixa([1, 2], 3)              -> None
    maior_soma_janela_fixa([4, 2, 1, 7, 8, 1], 3)  -> 16
    maior_soma_janela_fixa([-5, -2, -8, -1], 2)    -> -7
    maior_soma_janela_fixa([3, 5, 2], 1)           -> 5
    maior_soma_janela_fixa([3, 5, 2], 3)           -> 10

Restrições:
    0 <= len(nums) <= 200_000
    -10**9 <= nums[i] <= 10**9
    -10**5 <= k <= 200_000
    Não modifique a lista recebida.
    Se k <= 0 ou k > len(nums), devolva None.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — independente do tamanho da janela k.
    Espaço extra: O(1) — apenas a soma atual e a melhor soma.
"""

from __future__ import annotations


def maior_soma_janela_fixa(nums: list[int], k: int) -> int | None:
    """Calcula a maior soma de subarray contíguo de tamanho exato k em O(n)."""

    if k <= 0 or k > len(nums):
        return None
    soma = 0
    for i in range(k):
        soma += nums[i]
    melhor = soma
    for dir in range(k, len(nums)):
        soma += nums[dir] - nums[dir - k]
        if soma > melhor:
            melhor = soma
    return melhor
