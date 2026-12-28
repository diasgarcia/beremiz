"""Exercício 15 — Richest Customer Wealth (LeetCode 1672)

Enunciado (adaptado do LeetCode 1672):
Você recebe uma matriz accounts (m linhas por n colunas) em que
accounts[i][j] é a quantidade de moedas que o cliente i guarda no banco j.
A riqueza de um cliente é a soma de todas as suas contas. Implemente a função
maximum_wealth(accounts), que devolve a maior riqueza entre todos os clientes.
Trate a matriz recebida como somente leitura (não modifique linhas nem a
matriz). Para matriz vazia (0 linhas), devolva 0. Percorra a matriz por linhas
com laços manuais (for ou while), mantendo um acumulador por cliente.

Exemplos:
    maximum_wealth([])                                -> 0
    maximum_wealth([[5]])                             -> 5
    maximum_wealth([[1, 2, 3], [3, 2, 1]])            -> 6
    maximum_wealth([[1, 5], [7, 3], [3, 5]])          -> 10
    maximum_wealth([[2, 8, 7], [7, 1, 3], [1, 9, 5]]) -> 17
    maximum_wealth([[0, 0], [0, 0]])                  -> 0

Restrições:
    0 <= len(accounts) <= 100_000
    A matriz é retangular: todas as linhas têm o mesmo número de colunas.
    0 <= accounts[i][j] <= 10**9
    Não modifique a matriz recebida (nem as linhas internas).
    A riqueza do cliente i é a soma de accounts[i]; devolva a maior riqueza.
    Para matriz vazia (0 linhas), devolva 0.
    Percorra a matriz por linha com laços manuais (for ou while).
    Modo fundamentos: proibido sum(), min(), max(), sorted(), map(), filter(),
    reduce(), dict, set, Counter, re, itertools e funções prontas de
    agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(L x C) — cada célula visitada uma vez.
    Espaço extra: O(1) — apenas o acumulador da linha e o máximo.
"""

from __future__ import annotations


def maximum_wealth(accounts: list[list[int]]) -> int:
    """Devolve a maior riqueza entre os clientes de accounts."""

    maior_riqueza = 0

    for cliente in accounts:
        riqueza_atual = 0
        for saldo in cliente:
            riqueza_atual += saldo
        if riqueza_atual > maior_riqueza:
            maior_riqueza = riqueza_atual

    return maior_riqueza
