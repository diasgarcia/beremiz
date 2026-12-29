"""Exercício 06 — Permutations (LeetCode 46)

Enunciado:
Dada uma lista numeros contendo inteiros distintos, implemente a função
gerar_permutacoes(numeros) que retorna todas as permutações possíveis dos
elementos, em qualquer ordem.

Utilize backtracking com um vetor booleano de elementos usados (visitados),
marcando antes da chamada recursiva e desfazendo tanto a escolha no caminho
quanto a marcação de visitado na volta. Registre uma cópia da lista ao
atingir uma folha.

Exemplos:
    gerar_permutacoes([])        -> [[]]
    gerar_permutacoes([1])       -> [[1]]
    gerar_permutacoes([0, 1])    -> [[0, 1], [1, 0]]
    gerar_permutacoes([1, 2, 3]) -> [[1, 2, 3], [1, 3, 2], [2, 1, 3], [2, 3, 1], [3, 1, 2], [3, 2, 1]]

Restrições:
    0 <= len(numeros) <= 7
    Todos os elementos de numeros são distintos.
    Cada permutação retornada deve ser uma lista independente (cópia).
    Não modifique a lista de entrada.
    Modo fundamentos: proibidos itertools, permutations, combinations,
    product e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * n!) — são n! permutações, cada cópia custa O(n).
    Espaço extra: O(n) para pilha, caminho e vetor de visitados.
"""

from __future__ import annotations


def gerar_permutacoes(numeros: list[int]) -> list[list[int]]:
    """Retorna todas as permutações de uma lista de inteiros distintos."""

    resultados: list[list[int]] = []
    caminho: list[int] = []
    usados: list[bool] = [False] * len(numeros)

    def explorar() -> None:
        if len(caminho) == len(numeros):
            resultados.append(caminho.copy())
            return
        for i in range(len(numeros)):
            if usados[i]:
                continue
            usados[i] = True
            caminho.append(numeros[i])
            explorar()
            caminho.pop()
            usados[i] = False

    explorar()
    return resultados
