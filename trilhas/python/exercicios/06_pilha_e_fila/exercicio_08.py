"""Exercício 08 — Daily Temperatures (LeetCode 739)

Enunciado (adaptado do LeetCode 739):
Dada uma lista de inteiros temperatures representando as temperaturas diárias,
devolva uma nova lista answer tal que answer[i] seja o número de dias que você
precisa esperar após o dia i para encontrar uma temperatura estritamente mais
quente. Se não houver nenhum dia futuro com temperatura maior, answer[i] deve
ser 0. Trate a lista de entrada como somente leitura.

Exemplos:
    daily_temperatures([])                               -> []
    daily_temperatures([70])                             -> [0]
    daily_temperatures([73, 74, 75, 71, 69, 72, 76, 73]) -> [1, 1, 4, 2, 1, 1, 0, 0]
    daily_temperatures([30, 40, 50, 60])                 -> [1, 1, 1, 0]
    daily_temperatures([30, 60, 90])                     -> [1, 1, 0]
    daily_temperatures([80, 70, 60, 50])                 -> [0, 0, 0, 0]

Restrições:
    0 <= len(temperatures) <= 100_000
    30 <= temperatures[i] <= 100 (suporte também quaisquer inteiros)
    Não modifique a lista temperatures recebida.
    Use pilha monotônica decrescente de índices para obter tempo linear O(n).

Complexidade esperada:
    Tempo: O(n) — cada dia entra e sai da pilha no máximo uma vez.
    Espaço extra: O(n) — lista de resposta e pilha de índices pendentes.
"""

from __future__ import annotations


def daily_temperatures(temperatures: list[int]) -> list[int]:
    """Devolve quantos dias esperar até a próxima temperatura mais quente."""

    resposta = [0] * len(temperatures)
    pilha: list[int] = []

    for dia, temperatura in enumerate(temperatures):
        while pilha and temperatures[pilha[-1]] < temperatura:
            dia_anterior = pilha.pop()
            resposta[dia_anterior] = dia - dia_anterior
        pilha.append(dia)

    return resposta
