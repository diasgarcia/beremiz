"""Exercício 04 — A Fronteira dos Iguais

Enunciado:
Em um registro ordenado de pesos (que pode conter valores repetidos), queremos
descobrir rapidamente quantas vezes um peso alvo aparece sem varrer a lista
inteira. Implemente a função contar_ocorrencias(nums, alvo), que devolve a
quantidade de ocorrências de alvo em nums em tempo O(log n), combinando duas
buscas binárias: o limite esquerdo (primeira posição >= alvo) e o limite
direito (primeira posição > alvo). Trate a lista recebida como somente leitura.

Exemplos:
    contar_ocorrencias([], 3)                  -> 0
    contar_ocorrencias([3], 3)                 -> 1
    contar_ocorrencias([3], 2)                 -> 0
    contar_ocorrencias([1, 2, 2, 2, 3, 5], 2)  -> 3
    contar_ocorrencias([4, 4, 4, 4], 4)        -> 4
    contar_ocorrencias([1, 2, 5, 6], 3)        -> 0

Restrições:
    0 <= len(nums) <= 100_000
    -10**9 <= nums[i], alvo <= 10**9
    nums está ordenado em ordem não decrescente.
    Não modifique a lista nums recebida.
    Modo fundamentos: proibido usar busca binária pronta da biblioteca padrão.

Complexidade esperada:
    Tempo: O(log n) — duas buscas binárias de fronteira.
    Espaço extra: O(1) — apenas ponteiros auxiliares.
"""

from __future__ import annotations


def _limite_esquerdo(nums: list[int], alvo: int) -> int:
    esq = 0
    direita = len(nums)
    while esq < direita:
        meio = esq + (direita - esq) // 2
        if nums[meio] < alvo:
            esq = meio + 1
        else:
            direita = meio
    return esq


def _limite_direito(nums: list[int], alvo: int) -> int:
    esq = 0
    direita = len(nums)
    while esq < direita:
        meio = esq + (direita - esq) // 2
        if nums[meio] <= alvo:
            esq = meio + 1
        else:
            direita = meio
    return esq


def contar_ocorrencias(nums: list[int], alvo: int) -> int:
    """Conta quantas vezes alvo aparece em nums ordenado em tempo O(log n)."""

    return _limite_direito(nums, alvo) - _limite_esquerdo(nums, alvo)
