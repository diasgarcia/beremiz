"""Exercício 06 — O Espelho da Caravana

Enunciado:
Ao fechar o diário, o escrivão às vezes precisa reler a fila de fardos no
sentido oposto ao da pesagem. Implemente a função inverter(valores), que
devolve uma NOVA lista com os mesmos elementos de valores em ordem inversa,
sem modificar a lista recebida. Percorra a lista por índice, de trás para
frente (range decrescente), e construa o resultado com append.

Exemplos:
    inverter([])            -> []
    inverter([7])           -> [7]
    inverter([1, 2, 3])     -> [3, 2, 1]
    inverter([4, 4, 5])     -> [5, 4, 4]
    inverter([-2, 0, -5])   -> [-5, 0, -2]

Restrições:
    0 <= len(valores) <= 100_000
    -10**9 <= valores[i] <= 10**9
    Não modifique a lista recebida (nada de valores.reverse(), .sort() nem
    atribuição por índice).
    Devolva uma lista nova, construída por você (não a mesma referência).
    Percorra a lista por índice, de trás para frente (range decrescente).
    Proibido usar atalhos de inversão: valores[::-1], reversed() e
    valores.reverse().
    Modo fundamentos: use laços manuais (for/while). Proibido sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e funções prontas de agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — uma passada pela lista.
    Espaço extra: O(n) — a nova lista de resultado.
"""

from __future__ import annotations


def inverter(valores: list[int]) -> list[int]:
    """Devolve uma nova lista com os elementos de valores em ordem inversa."""

    lista_invertida: list[int] = []
    for i in range(len(valores) - 1, -1, -1):
        lista_invertida.append(valores[i])
    return lista_invertida
