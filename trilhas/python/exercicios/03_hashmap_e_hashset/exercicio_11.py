"""Exercício 11 — Trechos de Saldo Zero

Enunciado:
No livro-caixa da caravana, cada dia registra uma variação inteira de saldo
(positiva, negativa ou zero). O contador quer descobrir se existe algum
trecho contínuo não vazio de dias (subarray) cuja soma das variações seja
exatamente 0.
Implemente a função existe_subarray_soma_zero(valores), que devolve True se
existir pelo menos um subarray contínuo não vazio com soma 0, e False caso
contrário.
Use soma de prefixo acumulada junto a um set inicializado com {0}: sempre
que a soma acumulada se repetir (incluindo voltar a 0), significa que o
trecho entre as duas ocorrências somou exatamente zero.

Exemplos:
    existe_subarray_soma_zero([])               -> False
    existe_subarray_soma_zero([0])              -> True
    existe_subarray_soma_zero([5])              -> False
    existe_subarray_soma_zero([3, -3])          -> True
    existe_subarray_soma_zero([4, 2, -3, 1, 6]) -> True
    existe_subarray_soma_zero([1, 2, 3])        -> False

Restrições:
    0 <= len(valores) <= 100_000
    -10**9 <= valores[i] <= 10**9
    Não modifique a lista recebida.
    Modo fundamentos: use soma de prefixo + set ({0}) em O(n); proibido
    força bruta O(n²), sorted(), .sort() e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) médio — uma passagem acumulando prefixos.
    Espaço extra: O(n) — conjunto de somas de prefixo vistas.
"""

from __future__ import annotations


def existe_subarray_soma_zero(valores: list[int]) -> bool:
    """Devolve True se existir subarray contínuo não vazio com soma zero."""

    prefixos_vistos: set[int] = {0}
    soma_atual: int = 0
    for valor in valores:
        soma_atual += valor
        if soma_atual in prefixos_vistos:
            return True
        prefixos_vistos.add(soma_atual)
    return False
