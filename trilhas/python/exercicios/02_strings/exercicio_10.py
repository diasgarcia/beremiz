"""Exercício 10 — Longest Common Prefix (LeetCode 14)

Enunciado (adaptado do LeetCode 14):
Escreva uma função longest_common_prefix(strs) que encontre a maior string de
prefixo comum entre todas as strings de uma lista. Se não houver prefixo
comum (ou se a lista estiver vazia), devolva a string vazia "".
Compare coluna a coluna usando a primeira string como referência, validando o
tamanho de cada string antes de acessar o índice. Construa o prefixo com uma
lista de partes e um único "".join(partes) ao final; não concatene strings em
laço e não ordene a lista.

Exemplos:
    longest_common_prefix(["flower", "flow", "flight"]) -> "fl"
    longest_common_prefix(["dog", "racecar", "car"])    -> ""
    longest_common_prefix(["ab", "a"])                  -> "a"
    longest_common_prefix(["solo"])                     -> "solo"
    longest_common_prefix([])                           -> ""

Restrições:
    0 <= len(strs) <= 5_000
    0 <= len(strs[i]) <= 5_000
    strs[i] contém apenas letras minúsculas de 'a' a 'z' (ASCII) nos casos do
    LeetCode, mas a comparação funciona para quaisquer caracteres ASCII.
    Não modifique a lista recebida.
    Modo fundamentos: proibido os.path.commonprefix(), zip(), min(), max(),
    sum(), sorted(), .sort(), map(), filter(), reduce(), dict, set, Counter,
    re, itertools e startswith().

Complexidade esperada:
    Tempo: O(S), onde S é o total de caracteres comparados até a primeira
    divergência (no pior caso, k * m).
    Espaço extra: O(m) — buffer de partes para o prefixo devolvido.
"""

from __future__ import annotations


def longest_common_prefix(strs: list[str]) -> str:
    """Devolve o maior prefixo comum a todas as strings da lista."""

    if not strs:
        return ""
    primeira: str = strs[0]
    partes: list[str] = []
    total: int = len(strs)
    for coluna in range(len(primeira)):
        caractere: str = primeira[coluna]
        for linha in range(1, total):
            if coluna >= len(strs[linha]) or strs[linha][coluna] != caractere:
                return "".join(partes)
        partes.append(caractere)
    return "".join(partes)
