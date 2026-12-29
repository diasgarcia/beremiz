"""Exercício 02 — Fibonacci Number (LeetCode 509)

Enunciado:
A sequência de Fibonacci é definida por F(0) = 0, F(1) = 1 e, para todo
n >= 2, F(n) = F(n - 1) + F(n - 2). Implemente a função fibonacci(n) que
retorna o n-ésimo termo da sequência usando recursão com memoização manual
em um dicionário para evitar recomputar subproblemas repetidos.

Exemplos:
    fibonacci(0)  -> 0
    fibonacci(1)  -> 1
    fibonacci(2)  -> 1
    fibonacci(3)  -> 2
    fibonacci(4)  -> 3
    fibonacci(10) -> 55
    fibonacci(30) -> 832040

Restrições:
    0 <= n <= 300
    Use recursão com memoização manual (dicionário de estados resolvidos).
    Não utilize functools.lru_cache/cache no modo fundamentos.
    Modo fundamentos: proibidos itertools, permutations, combinations,
    product e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada subproblema de 0 até n é calculado no máximo uma vez.
    Espaço extra: O(n) — dicionário de memoização e pilha de chamadas.
"""

from __future__ import annotations


def fibonacci(n: int) -> int:
    """Retorna o n-ésimo número de Fibonacci via recursão com memoização."""

    memo: dict[int, int] = {0: 0, 1: 1}

    def calcular(k: int) -> int:
        if k in memo:
            return memo[k]
        memo[k] = calcular(k - 1) + calcular(k - 2)
        return memo[k]

    return calcular(n)
