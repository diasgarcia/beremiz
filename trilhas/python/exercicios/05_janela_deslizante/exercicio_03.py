"""Exercício 03 — Best Time to Buy and Sell Stock (LeetCode 121)

Enunciado (adaptado do LeetCode 121):
Você recebe uma lista prices em que prices[i] é o preço de uma ação no dia i.
Você quer maximizar seu lucro escolhendo um único dia para comprar e um dia
futuro diferente para vender. Implemente a função max_profit(prices), que
devolve o maior lucro possível. Se não houver lucro possível (por exemplo,
preços sempre em queda ou menos de dois dias), devolva 0. Mantenha a borda
esquerda esq no dia de menor preço já visto e avance a borda direita dir pelos
dias seguintes. Não modifique a lista recebida.

Exemplos:
    max_profit([])                     -> 0
    max_profit([7])                    -> 0
    max_profit([7, 1, 5, 3, 6, 4])     -> 5
    max_profit([7, 6, 4, 3, 1])        -> 0
    max_profit([2, 4, 1, 7])           -> 6

Restrições:
    0 <= len(prices) <= 200_000
    0 <= prices[i] <= 10**9
    Não modifique a lista recebida.
    A venda deve ocorrer estritamente depois da compra (esq < dir).
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada deslocando esq sempre que surgir preço menor.
    Espaço extra: O(1) — apenas ponteiro esquerdo e melhor lucro.
"""

from __future__ import annotations


def max_profit(prices: list[int]) -> int:
    """Calcula o maior lucro em uma única compra seguida de venda em O(n)."""

    esq = 0
    melhor = 0
    for dir in range(1, len(prices)):
        if prices[dir] < prices[esq]:
            esq = dir
        else:
            lucro = prices[dir] - prices[esq]
            if lucro > melhor:
                melhor = lucro
    return melhor
