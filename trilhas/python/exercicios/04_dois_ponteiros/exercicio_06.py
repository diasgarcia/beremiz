"""Exercício 06 — O Encontro de Duas Caravanas

Enunciado:
Duas caravanas chegam ao oásis já organizadas em ordem não-decrescente de peso
dos fardos. Implemente a função mesclar_ordenadas(a, b), que devolve uma NOVA
lista contendo todos os elementos de a e b em ordem não-decrescente, usando
dois ponteiros paralelos (um em cada lista) sem chamar sort ou sorted. Trate
as listas de entrada como somente leitura.

Exemplos:
    mesclar_ordenadas([], [])                    -> []
    mesclar_ordenadas([], [1, 2, 3])             -> [1, 2, 3]
    mesclar_ordenadas([1, 3, 5], [2, 4, 6])      -> [1, 2, 3, 4, 5, 6]
    mesclar_ordenadas([1, 2, 2], [2, 3])         -> [1, 2, 2, 2, 3]
    mesclar_ordenadas([-5, -1], [-3, 0, 4])      -> [-5, -3, -1, 0, 4]

Restrições:
    0 <= len(a), len(b) <= 100_000
    a e b já estão ordenadas em ordem não-decrescente.
    -10**9 <= a[i], b[j] <= 10**9
    Não modifique a nem b.
    Não reordene o resultado com sort() ou sorted(); faça o merge em O(n + m).
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n + m) — cada elemento de a e de b é copiado uma única vez.
    Espaço extra: O(n + m) — a nova lista mesclada.
"""

from __future__ import annotations


def mesclar_ordenadas(a: list[int], b: list[int]) -> list[int]:
    """Combina duas listas ordenadas em uma nova lista ordenada em O(n + m)."""

    i = 0
    j = 0
    resultado: list[int] = []
    while i < len(a) and j < len(b):
        if a[i] <= b[j]:
            resultado.append(a[i])
            i += 1
        else:
            resultado.append(b[j])
            j += 1
    while i < len(a):
        resultado.append(a[i])
        i += 1
    while j < len(b):
        resultado.append(b[j])
        j += 1
    return resultado
