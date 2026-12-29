"""Exercício 05 — Subsets (LeetCode 78)

Enunciado:
Dada uma lista numeros contendo inteiros distintos, implemente a função
gerar_subconjuntos(numeros) que retorna todos os subconjuntos possíveis
(o conjunto das partes), em qualquer ordem, sem subconjuntos duplicados.

Utilize backtracking com árvore de decisão incluir/excluir (ou laço por
índice inicial) e faça cópia do estado parcial ao registrar cada folha para
que mutações posteriores não corrompam subconjuntos já armazenados.

Exemplos:
    gerar_subconjuntos([])        -> [[]]
    gerar_subconjuntos([0])       -> [[], [0]]
    gerar_subconjuntos([1, 2, 3]) -> [[], [1], [2], [3], [1, 2], [1, 3], [2, 3], [1, 2, 3]]

Restrições:
    0 <= len(numeros) <= 12
    Todos os elementos de numeros são distintos.
    Cada subconjunto retornado deve ser uma lista independente (cópia).
    Não modifique a lista de entrada.
    Modo fundamentos: proibidos itertools, permutations, combinations,
    product e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * 2^n) — são 2^n subconjuntos, cada cópia custa até O(n).
    Espaço extra: O(n) na pilha de recursão (O(n * 2^n) para a saída).
"""

from __future__ import annotations


def gerar_subconjuntos(numeros: list[int]) -> list[list[int]]:
    """Retorna todos os subconjuntos de uma lista de inteiros distintos."""

    resultados: list[list[int]] = []
    caminho: list[int] = []

    def explorar(indice: int) -> None:
        if indice == len(numeros):
            resultados.append(caminho.copy())
            return
        explorar(indice + 1)
        caminho.append(numeros[indice])
        explorar(indice + 1)
        caminho.pop()

    explorar(0)
    return resultados
