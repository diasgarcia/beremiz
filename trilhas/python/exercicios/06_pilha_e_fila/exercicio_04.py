"""Exercício 04 — O Balanceador de Portas

Enunciado:
Um templo tem uma sequência de portas representadas por '(' (abertura) e ')'
(fechamento). A sequência pode estar desbalanceada, com portas abertas sem
fechamento ou fechamentos sem abertura prévia. Implemente a função
minimo_para_balancear(s), que devolve a quantidade mínima de parênteses que
precisam ser inseridos em qualquer posição para tornar a string s válida.

Exemplos:
    minimo_para_balancear("")       -> 0
    minimo_para_balancear("()")     -> 0
    minimo_para_balancear("())")    -> 1
    minimo_para_balancear("(((")    -> 3
    minimo_para_balancear(")(")     -> 2
    minimo_para_balancear("()))((") -> 4

Restrições:
    0 <= len(s) <= 100_000
    s contém apenas os caracteres '(' e ')'.
    Use pilha para rastrear as aberturas ainda pendentes e contabilize tanto
    os fechamentos órfãos quanto as aberturas que sobrarem ao final.

Complexidade esperada:
    Tempo: O(n) — uma passada pela string.
    Espaço extra: O(n) — pilha de aberturas pendentes.
"""

from __future__ import annotations


def minimo_para_balancear(s: str) -> int:
    """Devolve o mínimo de inserções de parênteses para tornar s balanceada."""

    pilha: list[str] = []
    insercoes = 0

    for caractere in s:
        if caractere == "(":
            pilha.append(caractere)
        elif pilha:
            pilha.pop()
        else:
            insercoes += 1

    return insercoes + len(pilha)
