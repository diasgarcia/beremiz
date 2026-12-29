"""Exercício 04 — A Balança Ordenada

Enunciado:
Você recebe uma lista de inteiros nums já ordenada em ordem não-decrescente e
um inteiro alvo. Implemente a função existe_par_com_soma(nums, alvo), que
devolve True se existirem dois índices distintos i e j (i < j) tais que
nums[i] + nums[j] == alvo, e False caso contrário. Aproveite a ordenação
usando dois ponteiros nas extremidades (esq e dir) sem alocar tabelas hash.

Exemplos:
    existe_par_com_soma([], 5)                   -> False
    existe_par_com_soma([5], 5)                  -> False
    existe_par_com_soma([2, 7, 11, 15], 9)       -> True
    existe_par_com_soma([-5, -2, 0, 3, 8], 1)    -> True
    existe_par_com_soma([1, 2, 3, 4], 10)        -> False
    existe_par_com_soma([3, 3], 6)               -> True

Restrições:
    0 <= len(nums) <= 200_000
    nums está ordenada em ordem não-decrescente.
    -10**9 <= nums[i], alvo <= 10**9
    Não modifique a lista recebida.
    Os dois elementos devem estar em índices distintos (i != j).
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada passo descarta uma extremidade.
    Espaço extra: O(1) — apenas os dois ponteiros.
"""

from __future__ import annotations


def existe_par_com_soma(nums: list[int], alvo: int) -> bool:
    """Verifica em O(n) e O(1) de espaço se há par somando alvo em lista ordenada."""

    esq = 0
    dir = len(nums) - 1
    while esq < dir:
        soma = nums[esq] + nums[dir]
        if soma == alvo:
            return True
        if soma < alvo:
            esq += 1
        else:
            dir -= 1
    return False
