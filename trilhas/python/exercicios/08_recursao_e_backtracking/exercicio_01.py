"""Exercício 01 — Soma Recursiva de Dígitos

Enunciado:
Dado um número inteiro não negativo n, implemente a função
soma_digitos_recursiva(n) que calcula e retorna a soma de todos os seus
dígitos decimais usando recursão (sem laços for/while e sem converter o
número para string).

Defina um caso-base explícito para números de um único dígito (n < 10) e um
passo recursivo que reduza o problema a cada chamada separando o último
dígito (n % 10) do restante do número (n // 10).

Exemplos:
    soma_digitos_recursiva(0)       -> 0
    soma_digitos_recursiva(7)       -> 7
    soma_digitos_recursiva(42)      -> 6
    soma_digitos_recursiva(1005)    -> 6
    soma_digitos_recursiva(999999)  -> 54

Restrições:
    0 <= n <= 10**18
    Resolva com recursão (caso-base claro e redução n // 10).
    Não converta n para string nem utilize laços iterativos.
    Modo fundamentos: proibidos itertools, permutations, combinations,
    product e bibliotecas externas.

Complexidade esperada:
    Tempo: O(d), onde d = quantidade de dígitos de n (O(log10 n)).
    Espaço extra: O(d) devido à pilha de chamadas recursivas.
"""

from __future__ import annotations


def soma_digitos_recursiva(n: int) -> int:
    """Retorna a soma dos dígitos decimais de n usando recursão."""

    if n < 10:
        return n
    return (n % 10) + soma_digitos_recursiva(n // 10)
