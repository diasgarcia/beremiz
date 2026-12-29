"""Exercício 06 — Find the Index of the First Occurrence in a String (LeetCode 28)

Enunciado (adaptado do LeetCode 28):
Dadas duas strings haystack e needle, devolva o índice da primeira ocorrência
de needle em haystack, ou -1 se needle não fizer parte de haystack.
O método corresponde ao strStr do LeetCode. Percorra haystack com um laço
manual e compare caractere a caractere com um laço interno; ao confirmar o
match, devolva o índice inicial. Não use atalhos prontos de busca.

Exemplos:
    str_str("sadbutsad", "sad")    -> 0
    str_str("leetcode", "leeto")   -> -1
    str_str("hello", "ll")         -> 2
    str_str("abc", "abcd")         -> -1
    str_str("abababa", "aba")      -> 0

Restrições:
    1 <= len(haystack) <= 100_000
    1 <= len(needle) <= 100_000
    haystack e needle contêm apenas letras minúsculas de 'a' a 'z' (ASCII).
    Devolva o índice da PRIMEIRA ocorrência (menor índice) ou -1.
    Use laços manuais aninhados: um laço para as posições iniciais de haystack
    e outro para conferir caractere a caractere.
    Modo fundamentos: proibido needle in haystack, haystack.find(),
    haystack.index(), haystack.count(), haystack.startswith(), expressões
    regulares e também sum(), min(), max(), sorted(), map(), filter(),
    reduce(), dict, set, Counter, re, itertools e atalhos como haystack[::-1].

Complexidade esperada:
    Tempo: O(n * m) no pior caso (n = len(haystack), m = len(needle)).
    Espaço extra: O(1) — apenas índices e contadores.
"""

from __future__ import annotations


def str_str(haystack: str, needle: str) -> int:
    """Devolve o índice da primeira ocorrência de needle em haystack, ou -1."""

    n: int = len(haystack)
    m: int = len(needle)
    for i in range(n - m + 1):
        for j in range(m):
            if haystack[i + j] != needle[j]:
                break
        else:
            return i
    return -1
