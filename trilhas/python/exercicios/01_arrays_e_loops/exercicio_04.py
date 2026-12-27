"""Exercício 04 — O Fardo Procurado

Enunciado:
Antes de fechar a carga, o escrivão precisa confirmar se um fardo de
determinado peso já está registrado na caravana. Implemente a função
contem(valores, alvo), que recebe uma lista de inteiros e um alvo inteiro e
devolve True se o alvo aparecer em qualquer posição da lista, ou False caso
contrário. Trate a lista recebida como somente leitura (não modifique a
entrada). Percorra a lista por índice (use for i in range(len(...))) e
encerre a busca assim que o alvo for encontrado, sem percorrer o resto.

Exemplos:
    contem([], 5)            -> False
    contem([5], 5)           -> True
    contem([3, 8, 1, 4], 8)  -> True
    contem([3, 8, 1, 4], 9)  -> False
    contem([-2, -1, 0], -1)  -> True

Restrições:
    0 <= len(valores) <= 100_000
    -10**9 <= valores[i] <= 10**9
    -10**9 <= alvo <= 10**9
    Não modifique a lista recebida.
    Devolva True se o alvo existir e False caso contrário.
    Percorra a lista por índice (use for i in range(len(...))).
    Use retorno antecipado quando encontrar o alvo.
    Não use o operador in para testar existência.
    Modo fundamentos: use laços manuais (for/while). Proibido sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e funções prontas de agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) no pior caso — uma passada com retorno antecipado.
    Espaço extra: O(1) — apenas o índice do laço.
"""

from __future__ import annotations


def contem(valores: list[int], alvo: int) -> bool:
    """Devolve True se alvo aparecer em valores, False caso contrário."""

    for i in range(len(valores)):
        if valores[i] == alvo:
            return True
    return False
