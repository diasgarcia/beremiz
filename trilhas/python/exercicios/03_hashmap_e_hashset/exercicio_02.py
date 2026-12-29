"""Exercício 02 — As Mercadorias em Comum

Enunciado:
Duas caravanas comparam seus manifestos de carga. Implemente a função
intersecao_e_exclusivos(primeira, segunda), que recebe duas listas de códigos
inteiros e devolve uma tupla (em_comum, somente_primeira) com duas novas
listas sem valores repetidos:
  - em_comum: códigos presentes tanto em primeira quanto em segunda;
  - somente_primeira: códigos presentes em primeira que não existem em segunda.
Ambas as listas devolvidas devem preservar a ordem de primeira aparição em
primeira. Não modifique as listas recebidas e não ordene o resultado.

Exemplos:
    intersecao_e_exclusivos([], [1, 2])                -> ([], [])
    intersecao_e_exclusivos([1, 2], [])                -> ([], [1, 2])
    intersecao_e_exclusivos([4, 2, 4, 1, 2], [2, 5])   -> ([2], [4, 1])
    intersecao_e_exclusivos([0, -1, 0], [-1, -1])      -> ([-1], [0])
    intersecao_e_exclusivos([3, 3, 3], [3])            -> ([3], [])

Restrições:
    0 <= len(primeira) <= 100_000
    0 <= len(segunda) <= 100_000
    -10**9 <= valores <= 10**9
    Não modifique as listas recebidas.
    Preserve a ordem de primeira aparição em primeira e elimine duplicados.
    Modo fundamentos: use set para consulta O(1) e deduplicação; proibido
    sorted(), .sort() e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n + m), onde n = len(primeira) e m = len(segunda).
    Espaço extra: O(n + m) — conjuntos auxiliares e listas de saída.
"""

from __future__ import annotations


def intersecao_e_exclusivos(
    primeira: list[int], segunda: list[int]
) -> tuple[list[int], list[int]]:
    """Devolve (em_comum, somente_primeira) deduplicados na ordem de primeira."""

    conjunto_segunda: set[int] = set(segunda)
    processados: set[int] = set()
    em_comum: list[int] = []
    somente_primeira: list[int] = []

    for codigo in primeira:
        if codigo in processados:
            continue
        processados.add(codigo)
        if codigo in conjunto_segunda:
            em_comum.append(codigo)
        else:
            somente_primeira.append(codigo)
    return (em_comum, somente_primeira)
