"""Exercício 08 — Barcos de Resgate nas Extremidades

Enunciado:
Um grupo de pessoas precisa atravessar o rio em barcos idênticos. Cada barco
suporta peso máximo igual a limite e transporta no máximo 2 pessoas por viagem.
Você recebe uma lista pesos_ordenados já ordenada em ordem não-decrescente
(onde cada peso é positivo e menor ou igual a limite) e o inteiro limite.
Implemente a função minimo_barcos_resgate(pesos_ordenados, limite), que
devolve a quantidade mínima de barcos necessária para levar todas as pessoas.
Use a escolha gulosa com dois ponteiros nas extremidades: tente emparelhar a
pessoa mais pesada com a mais leve; se não couberem juntas, a mais pesada
precisa ir sozinha.

Exemplos:
    minimo_barcos_resgate([], 5)              -> 0
    minimo_barcos_resgate([3], 5)             -> 1
    minimo_barcos_resgate([1, 2], 3)          -> 1
    minimo_barcos_resgate([1, 2, 2, 3], 3)    -> 3
    minimo_barcos_resgate([3, 3, 4, 5], 5)    -> 4

Restrições:
    0 <= len(pesos_ordenados) <= 200_000
    1 <= pesos_ordenados[i] <= limite <= 10**9
    pesos_ordenados já está ordenada em ordem não-decrescente.
    Não modifique a lista recebida.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada pessoa é embarcada uma única vez.
    Espaço extra: O(1) — apenas os ponteiros das extremidades e o contador.
"""

from __future__ import annotations


def minimo_barcos_resgate(pesos_ordenados: list[int], limite: int) -> int:
    """Calcula o mínimo de barcos em O(n) pareando a extremidade leve com a pesada."""

    esq = 0
    dir = len(pesos_ordenados) - 1
    barcos = 0
    while esq <= dir:
        if pesos_ordenados[esq] + pesos_ordenados[dir] <= limite:
            esq += 1
        dir -= 1
        barcos += 1
    return barcos
