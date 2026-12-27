"""Exercício 05 — As Pegadas do Fardo

Enunciado:
No diário da caravana, o escrivão anota os pesos dos fardos na ordem em que
foram pesados. Implemente a função primeira_e_ultima_posicao(valores, alvo),
que devolve a tupla (primeira, ultima) com o índice da primeira e o índice da
última ocorrência de alvo em valores. Se o alvo não aparecer, devolva
(-1, -1); se aparecer uma única vez, os dois índices são iguais. Trate a lista
recebida como somente leitura (não modifique a entrada). Percorra a lista por
índice (use for i in range(len(...))).

Exemplos:
    primeira_e_ultima_posicao([], 5)               -> (-1, -1)
    primeira_e_ultima_posicao([5], 5)              -> (0, 0)
    primeira_e_ultima_posicao([1, 2, 3], 2)        -> (1, 1)
    primeira_e_ultima_posicao([3, 8, 8, 1], 8)     -> (1, 2)
    primeira_e_ultima_posicao([4, 2, 4, 1, 4], 4)  -> (0, 4)
    primeira_e_ultima_posicao([1, 2, 3], 9)        -> (-1, -1)

Restrições:
    0 <= len(valores) <= 100_000
    -10**9 <= valores[i] <= 10**9
    -10**9 <= alvo <= 10**9
    Não modifique a lista recebida.
    Devolva os índices (não os valores).
    Use -1 como sentinela quando o alvo estiver ausente.
    Percorra a lista por índice (use for i in range(len(...))).
    Modo fundamentos: use laços manuais (for/while). Proibido sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e funções prontas de agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — uma ou duas passadas pela lista.
    Espaço extra: O(1) — apenas variáveis de índice.
"""

from __future__ import annotations


def primeira_e_ultima_posicao(valores: list[int], alvo: int) -> tuple[int, int]:
    """Devolve (primeira, ultima) posição de alvo em valores, ou (-1, -1)."""

    primeira = -1
    ultima = -1
    for i in range(len(valores)):
        if valores[i] == alvo:
            if primeira == -1:
                primeira = i
            ultima = i
    return primeira, ultima
