"""Exercício 07 — Combinações de Tamanho k com Poda

Enunciado:
Dados dois inteiros n e k, implemente a função combinacoes_de_tamanho_k(n, k)
que retorna todas as combinações de k números distintos escolhidos no
intervalo de 1 até n (inclusive), com cada combinação em ordem crescente.

Utilize backtracking controlando o índice inicial para evitar duplicatas e
aplique poda antecipada para interromper ramos quando a quantidade de
números restantes não for suficiente para completar k elementos.

Exemplos:
    combinacoes_de_tamanho_k(4, 2) -> [[1, 2], [1, 3], [1, 4], [2, 3], [2, 4], [3, 4]]
    combinacoes_de_tamanho_k(1, 1) -> [[1]]
    combinacoes_de_tamanho_k(3, 0) -> [[]]
    combinacoes_de_tamanho_k(2, 3) -> []

Restrições:
    0 <= n <= 16
    0 <= k <= 16
    Se k == 0, retorne [[]].
    Se k > n, retorne [].
    Cada combinação deve ser uma lista independente em ordem crescente.
    Modo fundamentos: proibidos itertools, permutations, combinations,
    product e bibliotecas externas.

Complexidade esperada:
    Tempo: O(k * C(n, k)) — apenas ramos capazes de completar k são abertos.
    Espaço extra: O(k) na pilha de chamadas e no caminho parcial.
"""

from __future__ import annotations


def combinacoes_de_tamanho_k(n: int, k: int) -> list[list[int]]:
    """Retorna todas as combinações de k números escolhidos em 1..n."""

    if k > n:
        return []
    resultados: list[list[int]] = []
    caminho: list[int] = []

    def explorar(inicio: int) -> None:
        if len(caminho) == k:
            resultados.append(caminho.copy())
            return
        faltam = k - len(caminho)
        limite_maximo = n - faltam + 1
        for numero in range(inicio, limite_maximo + 1):
            caminho.append(numero)
            explorar(numero + 1)
            caminho.pop()

    explorar(1)
    return resultados
