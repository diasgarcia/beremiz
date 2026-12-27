"""Exercício 12 — Find Pivot Index (LeetCode 724)

Enunciado (adaptado do LeetCode 724):
Dado um array de inteiros nums, devolva o índice de pivô ("pivot index").
O índice de pivô é o índice i tal que a soma de todos os números estritamente
à esquerda de i é igual à soma de todos os números estritamente à direita de
i. Se i estiver na borda esquerda, a soma à esquerda é 0 (não há elementos);
o mesmo vale para a borda direita. Se existirem vários índices de pivô,
devolva o menor deles. Se não existir pivô, devolva -1. Para lista vazia,
devolva -1.

Exemplos:
    pivot_index([])                   -> -1
    pivot_index([5])                  -> 0
    pivot_index([1, 7, 3, 6, 5, 6])   -> 3
    pivot_index([1, 2, 3])            -> -1
    pivot_index([2, 1, -1])           -> 0
    pivot_index([1, -1, 5])           -> 2

Restrições:
    0 <= len(nums) <= 100_000
    -10**9 <= nums[i] <= 10**9
    Não modifique a lista recebida.
    Índice de pivô: soma dos elementos à esquerda == soma dos elementos à direita.
    Devolva o menor índice de pivô ou -1 se não existir.
    Percorra a lista por índice (use for i in range(len(...))).
    Evite recalcular somas a cada índice (alvo: O(n), não O(n²)).
    Modo fundamentos: proibido sum(), min(), max(), sorted(), map(), filter(),
    reduce(), dict, set, Counter, re, itertools e funções prontas de
    agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — no máximo duas passadas pela lista.
    Espaço extra: O(1) — apenas acumuladores.
"""

from __future__ import annotations


def pivot_index(nums: list[int]) -> int:
    """Devolve o menor índice de pivô de nums, ou -1 se não existir."""

    soma_total = 0
    for i in range(len(nums)):
        soma_total += nums[i]

    soma_esquerda = 0
    for i in range(len(nums)):
        soma_direita = soma_total - soma_esquerda - nums[i]
        if soma_esquerda == soma_direita:
            return i
        soma_esquerda += nums[i]
    return -1
