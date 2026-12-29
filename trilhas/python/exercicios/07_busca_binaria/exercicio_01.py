"""Exercício 01 — Binary Search (LeetCode 704)

Enunciado (adaptado do LeetCode 704):
Dado um array de inteiros nums ordenado em ordem estritamente crescente e um
inteiro target, implemente a função search(nums, target) para encontrar target
em nums. Se target existir, devolva o seu índice; caso contrário, devolva -1.
Seu algoritmo deve rodar em tempo O(log n) usando busca binária com intervalo
fechado [esq, dir] e cálculo seguro do meio. Trate a lista recebida como
somente leitura.

Exemplos:
    search([], 5)                        -> -1
    search([5], 5)                       -> 0
    search([5], 3)                       -> -1
    search([-1, 0, 3, 5, 9, 12], 9)      -> 4
    search([-1, 0, 3, 5, 9, 12], 2)      -> -1

Restrições:
    0 <= len(nums) <= 100_000
    -10**9 <= nums[i], target <= 10**9
    Todos os elementos de nums são únicos e ordenados em ordem crescente.
    Não modifique a lista nums recebida.
    Modo fundamentos: proibido usar busca binária pronta da biblioteca padrão.

Complexidade esperada:
    Tempo: O(log n) — metade do intervalo descartada a cada passo.
    Espaço extra: O(1) — apenas os ponteiros de intervalo.
"""

from __future__ import annotations


def search(nums: list[int], target: int) -> int:
    """Busca target em nums ordenado usando busca binária exata em O(log n)."""

    esq = 0
    direita = len(nums) - 1

    while esq <= direita:
        meio = esq + (direita - esq) // 2
        valor = nums[meio]
        if valor == target:
            return meio
        if valor < target:
            esq = meio + 1
        else:
            direita = meio - 1

    return -1
