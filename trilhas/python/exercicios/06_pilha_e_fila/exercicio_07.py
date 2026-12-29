"""Exercício 07 — O Próximo Monte Mais Alto

Enunciado:
Ao longo de uma estrada há uma sequência de montes com alturas inteiras dadas
pela lista valores. Para cada posição i, queremos descobrir qual é o primeiro
valor estritamente maior que valores[i] situado à sua direita (isto é, o menor
índice j > i tal que valores[j] > valores[i]). Se não existir nenhum valor
maior à direita, registre -1 na posição i. Implemente a função
proximo_maior(valores), devolvendo uma nova lista com essas respostas sem
modificar a lista original.

Exemplos:
    proximo_maior([])                 -> []
    proximo_maior([5])                -> [-1]
    proximo_maior([2, 1, 2, 4, 3])    -> [4, 2, 4, -1, -1]
    proximo_maior([1, 2, 3, 4])       -> [2, 3, 4, -1]
    proximo_maior([4, 3, 2, 1])       -> [-1, -1, -1, -1]
    proximo_maior([5, 5, 5])          -> [-1, -1, -1]

Restrições:
    0 <= len(valores) <= 100_000
    -10**9 <= valores[i] <= 10**9
    Não modifique a lista valores recebida.
    Use uma pilha monotônica de índices para resolver em O(n).

Complexidade esperada:
    Tempo: O(n) — cada índice entra e sai da pilha no máximo uma vez.
    Espaço extra: O(n) — lista de respostas e pilha auxiliar.
"""

from __future__ import annotations


def proximo_maior(valores: list[int]) -> list[int]:
    """Devolve para cada posição o primeiro valor estritamente maior à direita, ou -1."""

    resultado = [-1] * len(valores)
    pilha: list[int] = []

    for indice, valor in enumerate(valores):
        while pilha and valores[pilha[-1]] < valor:
            anterior = pilha.pop()
            resultado[anterior] = valor
        pilha.append(indice)

    return resultado
