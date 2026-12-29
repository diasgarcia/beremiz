"""Exercício 05 — O Mercado de Frutas Únicas

Enunciado:
Ao caminhar por uma fileira de bancas numeradas pelo código da fruta vendida,
você quer escolher o maior trecho contíguo sem repetir nenhum código de fruta.
Implemente a função maior_subarray_elementos_distintos(itens), que devolve o
comprimento da maior janela contígua de inteiros em que todos os elementos são
distintos. Utilize janela deslizante com um conjunto (set) para rastrear os
elementos presentes na janela atual, encolhendo pela esquerda sempre que o
novo elemento já estiver presente. Não modifique a lista recebida.

Exemplos:
    maior_subarray_elementos_distintos([])                   -> 0
    maior_subarray_elementos_distintos([5])                  -> 1
    maior_subarray_elementos_distintos([7, 7, 7, 7])         -> 1
    maior_subarray_elementos_distintos([1, 2, 3, 4])         -> 4
    maior_subarray_elementos_distintos([1, 2, 1, 3, 4, 2, 5]) -> 5

Restrições:
    0 <= len(itens) <= 200_000
    -10**9 <= itens[i] <= 10**9
    Não modifique a lista recebida.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada elemento entra e sai do conjunto no máximo uma vez.
    Espaço extra: O(min(n, k)) — onde k é a quantidade de valores distintos.
"""

from __future__ import annotations


def maior_subarray_elementos_distintos(itens: list[int]) -> int:
    """Devolve o maior comprimento de subarray contíguo sem valores repetidos."""

    vistos: set[int] = set()
    esq = 0
    melhor = 0
    for dir, valor in enumerate(itens):
        while valor in vistos:
            vistos.remove(itens[esq])
            esq += 1
        vistos.add(valor)
        tamanho = dir - esq + 1
        if tamanho > melhor:
            melhor = tamanho
    return melhor
