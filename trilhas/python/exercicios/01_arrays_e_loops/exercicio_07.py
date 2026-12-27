"""Exercício 07 — As Subidas da Estrada

Enunciado:
Em cada trecho da estrada, o escrivão anota a altitude do terreno em uma
lista de inteiros. Implemente a função contar_subidas(valores), que devolve
quantas vezes o valor de uma posição é estritamente maior que o valor da
posição imediatamente anterior — ou seja, quantos trechos consecutivos são
de subida. Compare elementos vizinhos (valores[i] com valores[i + 1]) e trate
a lista recebida como somente leitura (não modifique a entrada). Para listas
vazias ou com um único elemento, a resposta é 0.

Exemplos:
    contar_subidas([])             -> 0
    contar_subidas([5])            -> 0
    contar_subidas([1, 2, 3])      -> 2
    contar_subidas([3, 2, 1])      -> 0
    contar_subidas([2, 2, 2])      -> 0
    contar_subidas([1, 3, 2, 4])   -> 2

Restrições:
    0 <= len(valores) <= 100_000
    -10**9 <= valores[i] <= 10**9
    Não modifique a lista recebida.
    Subida = valores[i + 1] > valores[i] (estritamente maior; empate não conta).
    Percorra a lista por índice (use for i in range(len(...))).
    Para listas vazias ou com um único elemento, devolva 0.
    Modo fundamentos: use laços manuais (for/while). Proibido sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e funções prontas de agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista.
    Espaço extra: O(1) — apenas o contador.
"""

from __future__ import annotations


def contar_subidas(valores: list[int]) -> int:
    """Devolve quantos pares vizinhos estão em subida estrita."""

    contador: int = 0
    for i in range(len(valores) - 1):
        if valores[i] < valores[i + 1]:
            contador += 1
    return contador
