"""Exercício 09 — Max Consecutive Ones (LeetCode 485)

Enunciado (adaptado do LeetCode 485):
Dado um array binário nums (contendo apenas 0s e 1s), devolva o número máximo
de 1s consecutivos no array. Trate a lista recebida como somente leitura (não
modifique a entrada). Percorra a lista por índice (use for i in range(len(...))).
Para lista vazia ou sem nenhum 1, a resposta é 0.

Exemplos:
    max_consecutive_ones([1, 1, 0, 1, 1, 1])  -> 3
    max_consecutive_ones([1, 0, 1, 1, 0, 1])  -> 2
    max_consecutive_ones([])                  -> 0
    max_consecutive_ones([0, 0, 0])           -> 0
    max_consecutive_ones([1])                 -> 1

Restrições:
    0 <= len(nums) <= 100_000
    nums[i] é 0 ou 1.
    Não modifique a lista recebida.
    Devolva 0 para lista vazia ou sem nenhum 1.
    Percorra a lista por índice (use for i in range(len(...))).
    Modo fundamentos: use laços manuais (for/while). Proibido sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e funções prontas de agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista.
    Espaço extra: O(1) — apenas contadores.
"""

from __future__ import annotations


def max_consecutive_ones(nums: list[int]) -> int:
    """Devolve o número máximo de 1s consecutivos em nums."""

    contador: int = 0
    melhor: int = 0
    for i in range(len(nums)):
        if nums[i] == 1:
            contador += 1
            if contador > melhor:
                melhor = contador
        else:
            contador = 0
    return melhor
