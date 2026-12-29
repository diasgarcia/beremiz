"""Exercício 05 — Valid Anagram (LeetCode 242)

Enunciado (adaptado do LeetCode 242):
Dadas duas strings s e t, devolva True se t for um anagrama de s, e False
caso contrário. Um anagrama utiliza exatamente os mesmos caracteres com as
mesmas quantidades, em qualquer ordem.
Resolva usando um dicionário de frequências genérico (que funciona inclusive
para caracteres Unicode arbitrários), sem ordenar nenhuma das strings:
  - se len(s) != len(t), retorne False imediatamente;
  - conte as frequências dos caracteres de s em um dict;
  - percorra t decrementando o contador e retorne False se algum caractere
    não existir ou ficar negativo.

Exemplos:
    is_anagram("anagram", "nagaram") -> True
    is_anagram("rat", "car")         -> False
    is_anagram("", "")               -> True
    is_anagram("a", "ab")            -> False
    is_anagram("café", "éfac")       -> True

Restrições:
    0 <= len(s), len(t) <= 100_000
    Suporta qualquer caractere Unicode (não assuma apenas 'a'..'z').
    Modo fundamentos: use dict nativo; proibido sorted(), .sort(),
    collections.Counter e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = len(s).
    Espaço extra: O(k), onde k é o número de caracteres distintos em s.
"""

from __future__ import annotations


def is_anagram(s: str, t: str) -> bool:
    """Devolve True se t for um anagrama exato de s."""

    if len(s) != len(t):
        return False
    frequencias: dict[str, int] = {}
    for caractere in s:
        frequencias[caractere] = frequencias.get(caractere, 0) + 1
    for caractere in t:
        restante: int = frequencias.get(caractere, 0) - 1
        if restante < 0:
            return False
        frequencias[caractere] = restante
    return True
