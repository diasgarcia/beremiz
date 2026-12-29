"""Exercício 04 — Ordenação por Intercalação (Merge Sort)

Enunciado:
Dada uma lista de inteiros numeros, implemente a função
ordenar_por_intercalacao(numeros) que devolve uma NOVA lista ordenada em
ordem crescente utilizando divisão e conquista (Merge Sort):
  - Caso-base: listas com 0 ou 1 elemento já estão ordenadas.
  - Divisão: separe a lista ao meio em duas metades.
  - Conquista: ordene recursivamente cada metade.
  - Combinação: intercale as duas metades ordenadas em tempo linear.

Não modifique a lista original recebida como entrada.

Exemplos:
    ordenar_por_intercalacao([])                 -> []
    ordenar_por_intercalacao([7])                -> [7]
    ordenar_por_intercalacao([3, 1, 2])          -> [1, 2, 3]
    ordenar_por_intercalacao([5, 2, 5, -1, 0])   -> [-1, 0, 2, 5, 5]
    ordenar_por_intercalacao([4, 3, 2, 1])       -> [1, 2, 3, 4]

Restrições:
    0 <= len(numeros) <= 50_000
    -10**9 <= numeros[i] <= 10**9
    Não utilize sorted() nem list.sort().
    Não modifique a lista de entrada.
    Modo fundamentos: proibidos itertools, permutations, combinations,
    product e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n log n) em todos os casos.
    Espaço extra: O(n) para listas intercaladas + O(log n) da pilha.
"""

from __future__ import annotations


def _intercalar(esquerda: list[int], direita: list[int]) -> list[int]:
    """Intercala duas listas já ordenadas em ordem crescente."""

    resultado: list[int] = []
    i = 0
    j = 0
    while i < len(esquerda) and j < len(direita):
        if esquerda[i] <= direita[j]:
            resultado.append(esquerda[i])
            i += 1
        else:
            resultado.append(direita[j])
            j += 1
    resultado.extend(esquerda[i:])
    resultado.extend(direita[j:])
    return resultado


def ordenar_por_intercalacao(numeros: list[int]) -> list[int]:
    """Retorna uma nova lista ordenada usando Merge Sort recursivo."""

    if len(numeros) <= 1:
        return numeros.copy()
    meio = len(numeros) // 2
    esquerda = ordenar_por_intercalacao(numeros[:meio])
    direita = ordenar_por_intercalacao(numeros[meio:])
    return _intercalar(esquerda, direita)
