"""Exercício 09 — Subconjuntos Únicos com Elementos Duplicados

Enunciado:
Dada uma lista numeros que pode conter elementos duplicados, implemente a
função subconjuntos_unicos(numeros) que retorna todos os subconjuntos
distintos possíveis, sem duplicatas na resposta.

Ordene uma cópia da entrada e aplique backtracking com índice inicial,
pulando elementos repetidos no mesmo nível da árvore de decisão (quando
i > inicio e ordenados[i] == ordenados[i - 1]).

Exemplos:
    subconjuntos_unicos([])        -> [[]]
    subconjuntos_unicos([0])       -> [[], [0]]
    subconjuntos_unicos([1, 2, 2]) -> [[], [1], [1, 2], [1, 2, 2], [2], [2, 2]]
    subconjuntos_unicos([2, 2, 2]) -> [[], [2], [2, 2], [2, 2, 2]]

Restrições:
    0 <= len(numeros) <= 12
    -20 <= numeros[i] <= 20
    A entrada pode conter elementos repetidos em qualquer ordem.
    Não modifique a lista numeros recebida.
    Modo fundamentos: proibidos itertools, permutations, combinations,
    product e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * 2^n) no pior caso (quando todos os elementos são distintos).
    Espaço extra: O(n) na pilha de chamadas e no caminho parcial.
"""

from __future__ import annotations


def subconjuntos_unicos(numeros: list[int]) -> list[list[int]]:
    """Retorna todos os subconjuntos distintos mesmo com duplicatas na entrada."""

    ordenados = sorted(numeros)
    resultados: list[list[int]] = []
    caminho: list[int] = []

    def explorar(inicio: int) -> None:
        resultados.append(caminho.copy())
        for i in range(inicio, len(ordenados)):
            if i > inicio and ordenados[i] == ordenados[i - 1]:
                continue
            caminho.append(ordenados[i])
            explorar(i + 1)
            caminho.pop()

    explorar(0)
    return resultados
