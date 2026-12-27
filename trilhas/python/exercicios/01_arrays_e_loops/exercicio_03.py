"""Exercício 03 — Os Fardos da Caravana

Enunciado:
Ao preparar a travessia, o escrivão pesou cada fardo da caravana e anotou os
pesos em uma lista de inteiros. Implemente a função maior_e_menor(valores),
que devolve a tupla (maior, menor) com o peso do fardo mais pesado e o peso
do fardo mais leve, nessa ordem. Trate a lista recebida como somente leitura
(não modifique a entrada). Se a lista estiver vazia, devolva None. Percorra
a lista por índice (use for i in range(len(...))).

Exemplos:
    maior_e_menor([])            -> None
    maior_e_menor([7])           -> (7, 7)
    maior_e_menor([3, 9, 1])     -> (9, 1)
    maior_e_menor([-5, -2, -9])  -> (-2, -9)

Restrições:
    0 <= len(valores) <= 100_000
    -10**9 <= valores[i] <= 10**9
    Não modifique a lista recebida.
    Para a lista vazia, devolva None.
    Devolva os extremos na ordem (maior, menor).
    Percorra a lista por índice (use for i in range(len(...))).
    Modo fundamentos: use laços manuais (for/while). Proibido sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e funções prontas de agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista.
    Espaço extra: O(1) — apenas as variáveis dos dois extremos.
"""

from __future__ import annotations


def maior_e_menor(valores: list[int]) -> tuple[int, int] | None:
    """Devolve a tupla (maior, menor) de valores, ou None se a lista for vazia."""

    if not valores:
        return None
    maior = valores[0]
    menor = valores[0]
    for i in range(len(valores)):
        if valores[i] > maior:
            maior = valores[i]
        if valores[i] < menor:
            menor = valores[i]
    return maior, menor
