"""Exercício 01 — O Balanço da Caravana

Enunciado:
Ao inventariar a carga de uma caravana, o escrivão precisa de dois números
calculados em uma única passada pela lista de valores inteiros: a soma de
todas as cargas e o produto de todos os fatores de carga. Implemente a
função soma_e_produto(valores), que devolve a tupla (soma, produto) com a
soma de todos os elementos e o produto de todos eles. Trate a lista recebida
como somente leitura (não modifique a entrada). Para a lista vazia, valem os
elementos neutros: soma 0 e produto 1.

Exemplos:
    soma_e_produto([])         -> (0, 1)
    soma_e_produto([7])        -> (7, 7)
    soma_e_produto([2, 3, 4])  -> (9, 24)
    soma_e_produto([-2, -3])   -> (-5, 6)

Restrições:
    0 <= len(valores) <= 100_000
    -10**9 <= valores[i] <= 10**9
    Não modifique a lista recebida.
    Modo fundamentos: use laços manuais (for/while). Proibido sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e funções prontas de agregação da biblioteca padrão.
    A lista vazia deve retornar (0, 1), os elementos neutros de cada operação.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista.
    Espaço extra: O(1) — apenas as variáveis acumuladoras.
"""

from __future__ import annotations


def soma_e_produto(valores: list[int]) -> tuple[int, int]:
    """Devolve (soma, produto) dos elementos de valores em uma única passada."""

    soma = 0
    produto = 1
    for valor in valores:
        soma += valor
        produto *= valor
    return soma, produto
