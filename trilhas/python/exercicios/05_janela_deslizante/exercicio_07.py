"""Exercício 07 — A Estrada com Reparos Limitados

Enunciado:
Você recebe uma lista binária bits contendo apenas 0 (trecho esburacado) e 1
(trecho bom) e um inteiro não-negativo k representando o número máximo de
trechos esburacados que podem ser reparados (transformados de 0 em 1).
Implemente a função maior_sequencia_uns_com_reparos(bits, k), que devolve o
comprimento da maior janela contígua contendo apenas 1s após reparar no máximo
k posições. Controle a janela contando quantos zeros existem dentro dela e
encolhendo pela esquerda sempre que zeros > k. Não modifique a lista recebida.

Exemplos:
    maior_sequencia_uns_com_reparos([], 2)                          -> 0
    maior_sequencia_uns_com_reparos([1, 1, 0, 0, 1, 1, 1, 0, 1], 2) -> 7
    maior_sequencia_uns_com_reparos([0, 0, 0], 0)                   -> 0
    maior_sequencia_uns_com_reparos([0, 0, 0], 5)                   -> 3
    maior_sequencia_uns_com_reparos([1, 0, 1, 0, 1], 1)             -> 3

Restrições:
    0 <= len(bits) <= 200_000
    bits[i] pertence a {0, 1}.
    0 <= k <= 200_000
    Não modifique a lista recebida.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada posição entra e sai da janela no máximo uma vez.
    Espaço extra: O(1) — apenas ponteiros e contagem de zeros na janela.
"""

from __future__ import annotations


def maior_sequencia_uns_com_reparos(bits: list[int], k: int) -> int:
    """Devolve o maior comprimento de janela com no máximo k zeros."""

    esq = 0
    zeros = 0
    melhor = 0
    for dir, bit in enumerate(bits):
        if bit == 0:
            zeros += 1
        while zeros > k:
            if bits[esq] == 0:
                zeros -= 1
            esq += 1
        tamanho = dir - esq + 1
        if tamanho > melhor:
            melhor = tamanho
    return melhor
