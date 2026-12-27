"""Exercício 08 — A Ladeira Mais Longa

Enunciado:
O diário da caravana anota a altitude de cada trecho da estrada. Uma subida
acontece quando o valor de uma posição é estritamente maior que o da posição
imediatamente anterior. Implemente a função maior_sequencia_subidas(valores),
que devolve o maior número de subidas consecutivas (pares vizinhos em subida,
um logo após o outro) encontrado na lista. Trate a lista recebida como somente
leitura (não modifique a entrada). Para listas vazias ou com um único
elemento, devolva 0. Percorra a lista por índice (use for i in range(len(...))).

Exemplos:
    maior_sequencia_subidas([])                     -> 0
    maior_sequencia_subidas([5])                    -> 0
    maior_sequencia_subidas([1, 2, 3])              -> 2
    maior_sequencia_subidas([3, 2, 1])              -> 0
    maior_sequencia_subidas([1, 3, 2, 4, 5, 6, 5])  -> 3
    maior_sequencia_subidas([1, 1, 2, 2, 3])        -> 1

Restrições:
    0 <= len(valores) <= 100_000
    -10**9 <= valores[i] <= 10**9
    Não modifique a lista recebida.
    Subida = valores[i + 1] > valores[i]; empate ou descida quebram a sequência.
    Devolva 0 para lista vazia ou com um único elemento.
    Percorra a lista por índice (use for i in range(len(...))).
    Modo fundamentos: use laços manuais (for/while). Proibido sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e funções prontas de agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista.
    Espaço extra: O(1) — apenas alguns contadores.
"""

from __future__ import annotations


def maior_sequencia_subidas(valores: list[int]) -> int:
    """Devolve o maior número de subidas consecutivas em valores."""

    contador = 0
    melhor = 0
    for i in range(len(valores) - 1):
        if valores[i] < valores[i + 1]:
            contador += 1
            if contador > melhor:
                melhor = contador
        else:
            contador = 0
    return melhor
