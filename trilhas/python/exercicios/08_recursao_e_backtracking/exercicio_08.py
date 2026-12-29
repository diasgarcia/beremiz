"""Exercício 08 — Combination Sum (LeetCode 39)

Enunciado:
Dada uma lista candidatos contendo inteiros positivos distintos e um inteiro
alvo, implemente a função combinacoes_com_soma(candidatos, alvo) que retorna
todas as combinações únicas de candidatos cuja soma seja exatamente igual a
alvo. O mesmo número pode ser escolhido quantas vezes forem necessárias.

Ordene os candidatos antes da busca e aplique backtracking mantendo o índice
inicial i (permitindo reutilizar candidatos[i] sem gerar permutações
duplicadas) com poda imediata quando candidatos[i] > restante.

Exemplos:
    combinacoes_com_soma([2, 3, 6, 7], 7) -> [[2, 2, 3], [7]]
    combinacoes_com_soma([2, 3, 5], 8)    -> [[2, 2, 2, 2], [2, 3, 3], [3, 5]]
    combinacoes_com_soma([2], 1)          -> []
    combinacoes_com_soma([3, 5], 0)       -> [[]]

Restrições:
    0 <= len(candidatos) <= 30
    1 <= candidatos[i] <= 200 (todos distintos)
    0 <= alvo <= 40
    Não modifique a lista candidatos recebida.
    Modo fundamentos: proibidos itertools, permutations, combinations,
    product e bibliotecas externas.

Complexidade esperada:
    Tempo: O(N^(T/M + 1)) no pior caso, onde N = len(candidatos), T = alvo e
    M = menor candidato (bastante reduzido na prática pela poda).
    Espaço extra: O(T/M) na pilha de recursão e no caminho parcial.
"""

from __future__ import annotations


def combinacoes_com_soma(candidatos: list[int], alvo: int) -> list[list[int]]:
    """Retorna todas as combinações únicas de candidatos que somam alvo."""

    ordenados = sorted(candidatos)
    resultados: list[list[int]] = []
    caminho: list[int] = []

    def explorar(inicio: int, restante: int) -> None:
        if restante == 0:
            resultados.append(caminho.copy())
            return
        for i in range(inicio, len(ordenados)):
            valor = ordenados[i]
            if valor > restante:
                break
            caminho.append(valor)
            explorar(i, restante - valor)
            caminho.pop()

    explorar(0, alvo)
    return resultados
