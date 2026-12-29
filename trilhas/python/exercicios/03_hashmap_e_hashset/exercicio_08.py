"""Exercício 08 — Two Sum (LeetCode 1)

Enunciado (adaptado do LeetCode 1):
Dado um array de inteiros nums e um inteiro target, devolva os índices [i, j]
(com i < j) dos dois elementos cuja soma é igual a target. Se nenhum par
somar target, devolva [].
Regras:
  - cada elemento pode ser usado no máximo uma vez (nunca devolva [i, i]);
  - resolva em passagem única guardando em um dict o mapeamento
    valor -> índice;
  - consulte complemento = target - num no dict ANTES de gravar
    vistos[num] = i;
  - não ordene nem modifique a lista recebida.

Exemplos:
    two_sum([2, 7, 11, 15], 9)  -> [0, 1]
    two_sum([3, 2, 4], 6)       -> [1, 2]
    two_sum([3, 3], 6)          -> [0, 1]
    two_sum([-3, 4, 3, 90], 0)  -> [0, 2]
    two_sum([1, 2, 3], 10)      -> []

Restrições:
    0 <= len(nums) <= 100_000
    -10**9 <= nums[i], target <= 10**9
    Não modifique a lista recebida.
    Modo fundamentos: use dict em passagem única; proibido sorted(), .sort()
    e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) médio — uma passagem com consulta e inserção O(1).
    Espaço extra: O(n) — dicionário de valores vistos e seus índices.
"""

from __future__ import annotations


def two_sum(nums: list[int], target: int) -> list[int]:
    """Devolve [i, j] com i < j tal que nums[i] + nums[j] == target, ou []."""

    vistos: dict[int, int] = {}
    for indice, num in enumerate(nums):
        complemento: int = target - num
        if complemento in vistos:
            return [vistos[complemento], indice]
        vistos[num] = indice
    return []
