"""Exercício 09 — Container With Most Water (LeetCode 11)

Enunciado (adaptado do LeetCode 11):
Você recebe uma lista de inteiros não-negativos height representando as alturas
de paredes verticais igualmente espaçadas ao longo do eixo horizontal. Duas
paredes nas posições i e j (i < j) formam um reservatório capaz de armazenar
min(height[i], height[j]) * (j - i) unidades de água. Implemente a função
max_area(height), que devolve a maior quantidade de água que um reservatório
pode conter. Se houver menos de duas paredes, devolva 0. Resolva com dois
ponteiros nas extremidades avançando sempre a parede mais baixa.

Exemplos:
    max_area([])                          -> 0
    max_area([5])                         -> 0
    max_area([1, 1])                      -> 1
    max_area([1, 8, 6, 2, 5, 4, 8, 3, 7]) -> 49
    max_area([0, 5, 0])                   -> 0
    max_area([4, 3, 2, 1, 4])             -> 16

Restrições:
    0 <= len(height) <= 200_000
    0 <= height[i] <= 10**9
    Não modifique a lista recebida.
    Não use busca quadrática O(n^2).
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada ponteiro avança em uma única direção até o encontro.
    Espaço extra: O(1) — apenas ponteiros e a maior área encontrada.
"""

from __future__ import annotations


def max_area(height: list[int]) -> int:
    """Calcula a maior área de água entre duas paredes usando escolha gulosa."""

    esq = 0
    dir = len(height) - 1
    melhor = 0
    while esq < dir:
        altura = min(height[esq], height[dir])
        area = altura * (dir - esq)
        if area > melhor:
            melhor = area
        if height[esq] < height[dir]:
            esq += 1
        else:
            dir -= 1
    return melhor
