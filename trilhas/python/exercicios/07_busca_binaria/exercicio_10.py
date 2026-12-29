"""Exercício 10 — Koko Eating Bananas (LeetCode 875)

Enunciado (adaptado do LeetCode 875):
Koko adora bananas. Existem n pilhas de bananas, onde a pilha i tem piles[i]
bananas, e os guardas retornam em h horas. Koko escolhe uma velocidade inteira
de consumo k >= 1 (bananas por hora). A cada hora ela escolhe uma pilha e come
k bananas dela; se a pilha tiver menos de k bananas, come todas as restantes e
não come de outra pilha naquela hora. Implemente a função
min_eating_speed(piles, h), que devolve a menor velocidade inteira k tal que
Koko consiga comer todas as bananas em no máximo h horas. Para lista vazia,
devolva 0. Trate a lista recebida como somente leitura.

Exemplos:
    min_eating_speed([], 5)                     -> 0
    min_eating_speed([10], 1)                   -> 10
    min_eating_speed([3, 6, 7, 11], 8)          -> 4
    min_eating_speed([30, 11, 23, 4, 20], 5)    -> 30
    min_eating_speed([30, 11, 23, 4, 20], 6)    -> 23

Restrições:
    0 <= len(piles) <= 100_000
    1 <= piles[i] <= 10**9
    len(piles) <= h <= 10**9 (quando piles não é vazia)
    Não modifique a lista piles recebida.
    Calcule horas por pilha com aritmética inteira exata: (pilha + k - 1) // k.
    Modo fundamentos: proibido usar busca binária pronta da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n log(max(piles))) — busca binária no espaço de velocidades [1, max(piles)].
    Espaço extra: O(1) — apenas ponteiros e acumulador de horas.
"""

from __future__ import annotations


def _horas_necessarias(piles: list[int], velocidade: int) -> int:
    total = 0
    for pilha in piles:
        total += (pilha + velocidade - 1) // velocidade
    return total


def min_eating_speed(piles: list[int], h: int) -> int:
    """Devolve a menor velocidade inteira k para consumir todas as pilhas em até h horas."""

    if not piles:
        return 0

    esq = 1
    direita = max(piles)

    while esq < direita:
        meio = esq + (direita - esq) // 2
        if _horas_necessarias(piles, meio) <= h:
            direita = meio
        else:
            esq = meio + 1

    return esq
