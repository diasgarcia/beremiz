"""Exercício 06 — Longest Substring Without Repeating Characters (LeetCode 3)

Enunciado (adaptado do LeetCode 3):
Dada uma string s, encontre o comprimento da maior substring contígua sem
caracteres repetidos. Implemente a função length_of_longest_substring(s), que
devolve esse comprimento inteiro. Utilize janela deslizante com um dicionário
registrando a última posição vista de cada caractere, saltando a borda
esquerda esq diretamente para ultima_pos[c] + 1 sempre que a ocorrência
anterior ainda estiver dentro da janela atual.

Exemplos:
    length_of_longest_substring("")         -> 0
    length_of_longest_substring("a")        -> 1
    length_of_longest_substring("abcabcbb") -> 3
    length_of_longest_substring("bbbbb")    -> 1
    length_of_longest_substring("pwwkew")   -> 3
    length_of_longest_substring("abba")     -> 2

Restrições:
    0 <= len(s) <= 200_000
    s pode conter letras, dígitos, espaços e símbolos Unicode/ASCII.
    Cuide para que esq nunca retroceda ao consultar uma ocorrência antiga fora
    da janela atual.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela string.
    Espaço extra: O(min(n, |alfabeto|)) — dicionário de últimas posições.
"""

from __future__ import annotations


def length_of_longest_substring(s: str) -> int:
    """Devolve o comprimento da maior substring sem caracteres repetidos."""

    ultima_pos: dict[str, int] = {}
    esq = 0
    melhor = 0
    for dir, ch in enumerate(s):
        if ch in ultima_pos and ultima_pos[ch] >= esq:
            esq = ultima_pos[ch] + 1
        ultima_pos[ch] = dir
        tamanho = dir - esq + 1
        if tamanho > melhor:
            melhor = tamanho
    return melhor
