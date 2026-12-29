"""Exercício 03 — Exponenciação Rápida por Divisão e Conquista

Enunciado:
Dados dois inteiros base e expoente (com expoente >= 0), implemente a função
potencia_rapida(base, expoente) que calcula base elevado a expoente em tempo
logarítmico usando divisão e conquista recursiva.

A cada chamada, divida o expoente por 2, calcule o resultado da metade uma
única vez e combine:
  - se expoente == 0, retorne 1;
  - se expoente for par, retorne metade * metade;
  - se expoente for ímpar, retorne metade * metade * base.

Exemplos:
    potencia_rapida(2, 0)  -> 1
    potencia_rapida(5, 1)  -> 5
    potencia_rapida(2, 10) -> 1024
    potencia_rapida(3, 5)  -> 243
    potencia_rapida(-2, 3) -> -8
    potencia_rapida(-2, 4) -> 16
    potencia_rapida(0, 5)  -> 0

Restrições:
    -100 <= base <= 100
    0 <= expoente <= 10_000
    Convenção: potencia_rapida(0, 0) -> 1.
    Não utilize o operador ** nem a função pronta pow().
    Modo fundamentos: proibidos itertools, permutations, combinations,
    product e bibliotecas externas.

Complexidade esperada:
    Tempo: O(log expoente) multiplicações.
    Espaço extra: O(log expoente) devido à pilha de chamadas recursivas.
"""

from __future__ import annotations


def potencia_rapida(base: int, expoente: int) -> int:
    """Calcula base elevado a expoente via divisão e conquista."""

    if expoente == 0:
        return 1
    metade = potencia_rapida(base, expoente // 2)
    if expoente % 2 == 0:
        return metade * metade
    return metade * metade * base
