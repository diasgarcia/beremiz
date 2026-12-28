"""Exercício 13 — Os Pares Equilibrados da Caravana

Enunciado:
Na fila da caravana, cada fardo tem um peso. O escrivão quer contar quantos
pares de fardos — em posições distintas i < j da fila — têm a soma dos pesos
igual a um valor alvo. Implemente a função contar_pares_soma(valores, alvo),
que devolve essa contagem. Cada par de posições (i, j) com i < j deve ser
examinado uma única vez; posições diferentes com o mesmo peso contam como
pares diferentes. Percorra a lista com dois laços aninhados manuais (for ou
while) e trate a lista recebida como somente leitura (não modifique a
entrada). Para listas vazias ou com um único elemento, devolva 0.

Exemplos:
    contar_pares_soma([], 5)             -> 0
    contar_pares_soma([3], 5)            -> 0
    contar_pares_soma([1, 2], 3)         -> 1
    contar_pares_soma([1, 2, 3], 4)      -> 1
    contar_pares_soma([2, 7, 11, 15], 9) -> 1
    contar_pares_soma([1, 1, 1], 2)      -> 3

Restrições:
    0 <= len(valores) <= 5_000
    -10**9 <= valores[i] <= 10**9 e -10**9 <= alvo <= 10**9
    Não modifique a lista recebida.
    Par válido: i < j e valores[i] + valores[j] == alvo; cada par é contado uma vez.
    Posições diferentes com valores iguais contam como pares distintos.
    Use dois laços aninhados manuais (for ou while), sem atalhos.
    Modo fundamentos: proibido sum(), min(), max(), sorted(), map(), filter(),
    reduce(), dict, set, Counter, re, itertools e funções prontas de
    agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n²) — a força bruta examina todos os pares i < j (n(n-1)/2).
    Espaço extra: O(1) — apenas o contador.
"""

from __future__ import annotations


def contar_pares_soma(valores: list[int], alvo: int) -> int:
    """Conta os pares (i < j) cujos valores somam alvo."""

    n = len(valores)
    contagem = 0
    for i in range(n):
        for j in range(i + 1, n):
            if valores[i] + valores[j] == alvo:
                contagem += 1
    return contagem
