"""Exercício 10 — O Peso Acumulado da Caravana

Enunciado:
Na fila da caravana, cada fardo tem um peso anotado no diário. O escrivão
quer saber, para cada fardo, qual é o peso total dos fardos que vieram ANTES
dele na fila. Implemente a função somas_anteriores(valores), que devolve uma
NOVA lista onde a posição i contém a soma de todos os elementos de índices
menores que i (a soma prefixa estrita, ou "soma esquerda" do índice i). A
primeira posição é sempre 0 e, para lista vazia, devolva []. Percorra a lista
com um único laço manual (for ou while), mantendo um acumulador. Trate a
lista recebida como somente leitura (não modifique a entrada).

Exemplos:
    somas_anteriores([])            -> []
    somas_anteriores([7])           -> [0]
    somas_anteriores([2, 5])        -> [0, 2]
    somas_anteriores([1, 2, 3])     -> [0, 1, 3]
    somas_anteriores([2, 1, 3])     -> [0, 2, 3]
    somas_anteriores([-2, 0, -5])   -> [0, -2, -2]

Restrições:
    0 <= len(valores) <= 100_000
    -10**9 <= valores[i] <= 10**9
    Não modifique a lista recebida.
    Devolva uma lista nova, construída por você (não a mesma referência).
    A posição i guarda a soma dos elementos de índices menores que i
    (a primeira posição é sempre 0).
    Use um único laço manual (for ou while) com um acumulador.
    Modo fundamentos: proibido sum(), min(), max(), sorted(), map(), filter(),
    reduce(), dict, set, Counter, re, itertools e funções prontas de
    agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista.
    Espaço extra: O(n) — a nova lista de resultado.
"""

from __future__ import annotations


def somas_anteriores(valores: list[int]) -> list[int]:
    """Devolve, para cada índice, a soma dos elementos anteriores a ele."""

    resultado: list[int] = []
    acumulado: int = 0
    for valor in valores:
        resultado.append(acumulado)
        acumulado += valor
    return resultado
