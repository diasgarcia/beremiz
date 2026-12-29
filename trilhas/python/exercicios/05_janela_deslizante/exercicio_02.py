"""Exercício 02 — A Caravana Dentro do Orçamento

Enunciado:
Você recebe uma lista de custos não-negativos custos (cada posição é o custo
de uma etapa consecutiva de uma viagem) e um inteiro orcamento. Implemente a
função maior_subarray_ate_orcamento(custos, orcamento), que devolve o MAIOR
comprimento de um subarray contíguo cuja soma seja menor ou igual a orcamento.
Se nenhum elemento couber no orçamento ou a lista for vazia, devolva 0. Expanda
a janela pela direita e encolha pela esquerda (com while) sempre que a soma
ultrapassar orcamento. Não modifique a lista recebida.

Exemplos:
    maior_subarray_ate_orcamento([], 10)                -> 0
    maior_subarray_ate_orcamento([3, 1, 2, 7, 4, 2, 1, 1, 5], 8) -> 4
    maior_subarray_ate_orcamento([5, 6, 7], 4)          -> 0
    maior_subarray_ate_orcamento([0, 0, 0], 0)          -> 3
    maior_subarray_ate_orcamento([2, 2, 2], 10)         -> 3

Restrições:
    0 <= len(custos) <= 200_000
    0 <= custos[i] <= 10**9
    -10**9 <= orcamento <= 10**15
    Não modifique a lista recebida.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada ponteiro avança no máximo n vezes.
    Espaço extra: O(1) — apenas ponteiros, soma da janela e melhor tamanho.
"""

from __future__ import annotations


def maior_subarray_ate_orcamento(custos: list[int], orcamento: int) -> int:
    """Devolve o maior comprimento de subarray contíguo com soma <= orcamento."""

    if orcamento < 0:
        return 0
    esq = 0
    soma = 0
    melhor = 0
    for dir in range(len(custos)):
        soma += custos[dir]
        while soma > orcamento and esq <= dir:
            soma -= custos[esq]
            esq += 1
        tamanho = dir - esq + 1
        if tamanho > melhor:
            melhor = tamanho
    return melhor
