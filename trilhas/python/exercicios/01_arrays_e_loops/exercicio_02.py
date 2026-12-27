"""Exercício 02 — O Painel de Sobrecarga da Caravana

Enunciado:
Na travessia do deserto, cada baú da caravana tem um sensor de temperatura.
O painel registra duas listas paralelas de mesmo tamanho: leituras[i] é a
temperatura atual do baú i e limites[i] é a temperatura máxima tolerada
para aquele baú. Implemente a função contar_sobrecargas(leituras, limites),
que devolve quantos baús estão com a leitura estritamente acima do seu
próprio limite (leitura igual ao limite não conta como sobrecarga).
Percorra as duas listas pelos seus índices, comparando leitura e limite na
mesma posição. Trate as listas recebidas como somente leitura (não
modifique a entrada). Para listas vazias, a resposta é 0.

Exemplos:
    contar_sobrecargas([], [])                                  -> 0
    contar_sobrecargas([5], [4])                                -> 1
    contar_sobrecargas([5], [5])                                -> 0
    contar_sobrecargas([10, 20, 30], [5, 15, 25])               -> 3
    contar_sobrecargas([11, 2, 13, 4, 15], [10, 2, 12, 5, 14])  -> 3

Restrições:
    0 <= len(leituras) == len(limites) <= 100_000
    -10**9 <= leituras[i] <= 10**9
    -10**9 <= limites[i] <= 10**9
    Não modifique as listas recebidas.
    Percorra as duas listas por índice (use for i in range(len(...))).
    Só conta sobrecarga quando leituras[i] > limites[i] (estritamente maior).
    Modo fundamentos: use laços manuais (for/while). Proibido sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e funções prontas de agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — uma única passada pelas duas listas em paralelo.
    Espaço extra: O(1) — apenas o contador.
"""

from __future__ import annotations


def contar_sobrecargas(leituras: list[int], limites: list[int]) -> int:
    """Devolve quantas posições têm leitura estritamente acima do limite."""

    sobrecargas = 0
    for i in range(len(leituras)):
        leitura = leituras[i]
        limite = limites[i]
        if leitura > limite:
            sobrecargas += 1
    return sobrecargas
