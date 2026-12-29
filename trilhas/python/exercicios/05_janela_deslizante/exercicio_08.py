"""Exercício 08 — Longest Repeating Character Replacement (LeetCode 424)

Enunciado (adaptado do LeetCode 424):
Você recebe uma string s composta por letras maiúsculas inglesas e um inteiro
não-negativo k. Em uma operação, você pode escolher qualquer caractere da
string e trocá-lo por qualquer outra letra maiúscula. É permitido realizar no
máximo k operações. Implemente a função character_replacement(s, k), que
devolve o comprimento da maior substring contendo apenas a mesma letra que
pode ser obtida após realizar no máximo k substituições. Mantenha um mapa de
frequências da janela e a maior frequência observada para validar em O(1) se
tamanho_da_janela - maior_freq <= k.

Exemplos:
    character_replacement("", 2)        -> 0
    character_replacement("ABAB", 2)    -> 4
    character_replacement("AABABBA", 1) -> 4
    character_replacement("AAAA", 0)    -> 4
    character_replacement("ABCD", 0)    -> 1
    character_replacement("ABCDE", 10)  -> 5

Restrições:
    0 <= len(s) <= 200_000
    s contém apenas letras maiúsculas A-Z.
    0 <= k <= 200_000
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — janela deslizante com contagem de frequências em O(1) por passo.
    Espaço extra: O(1) — no máximo 26 entradas no mapa de frequências.
"""

from __future__ import annotations


def character_replacement(s: str, k: int) -> int:
    """Devolve a maior substring de letras iguais possível com até k substituições."""

    contagem: dict[str, int] = {}
    esq = 0
    maior_freq = 0
    melhor = 0
    for dir, ch in enumerate(s):
        freq = contagem.get(ch, 0) + 1
        contagem[ch] = freq
        if freq > maior_freq:
            maior_freq = freq
        while (dir - esq + 1) - maior_freq > k:
            contagem[s[esq]] -= 1
            esq += 1
        tamanho = dir - esq + 1
        if tamanho > melhor:
            melhor = tamanho
    return melhor
