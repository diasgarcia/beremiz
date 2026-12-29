"""Exercício 10 — Group Anagrams (LeetCode 49)

Enunciado (adaptado do LeetCode 49):
Dada uma lista de strings strs (contendo apenas letras minúsculas ASCII de
'a' a 'z', podendo incluir strings vazias ""), agrupe as strings que são
anagramas entre si e devolva uma lista de grupos (list[list[str]]).
Regras:
  - NÃO ordene as letras de cada palavra como atalho! Construa uma chave
    canônica de frequências com 26 contadores (tuple[int, ...]) em O(k) por
    palavra;
  - preserve a ordem de primeira aparição de cada grupo e a ordem original
    das palavras dentro de cada grupo;
  - lista vazia devolve [];
  - não modifique a lista recebida.

Exemplos:
    group_anagrams([]) -> []
    group_anagrams([""]) -> [[""]]
    group_anagrams(["a"]) -> [["a"]]
    group_anagrams(["eat", "tea", "tan", "ate", "nat", "bat"])
        -> [["eat", "tea", "ate"], ["tan", "nat"], ["bat"]]

Restrições:
    0 <= len(strs) <= 10_000
    0 <= len(strs[i]) <= 100
    strs[i] contém apenas letras minúsculas ASCII ('a'..'z').
    Não modifique a lista recebida.
    Modo fundamentos: use chave canônica de frequências em tuple[int, ...]
    com dict nativo; proibido sorted(), .sort(), collections.defaultdict,
    collections.Counter e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * (k + 26)) = O(n * k), onde n = len(strs) e k = tamanho
    médio das palavras.
    Espaço extra: O(n * k) — grupos e chaves armazenados no dicionário.
"""

from __future__ import annotations


def _assinatura_frequencia(palavra: str) -> tuple[int, ...]:
    """Constrói a chave canônica de 26 contagens para uma palavra 'a'..'z'."""

    contagem: list[int] = [0] * 26
    base: int = ord("a")
    for caractere in palavra:
        contagem[ord(caractere) - base] += 1
    return tuple(contagem)


def group_anagrams(strs: list[str]) -> list[list[str]]:
    """Agrupa anagramas usando assinatura de frequências como chave canônica."""

    grupos: dict[tuple[int, ...], list[str]] = {}
    for palavra in strs:
        chave: tuple[int, ...] = _assinatura_frequencia(palavra)
        if chave not in grupos:
            grupos[chave] = []
        grupos[chave].append(palavra)
    return list(grupos.values())
