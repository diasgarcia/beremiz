"""Exercício 11 — A Balança das Letras

Enunciado:
Para decifrar inscrições antigas, o escriba analisa qual letra do alfabeto
aparece com mais frequência em um texto. Implemente a função
letra_mais_frequente(texto), que devolve uma tupla (letra, contagem) com a
letra ASCII (de 'a' a 'z', sempre em minúscula) que ocorre mais vezes em
texto e sua respectiva quantidade.
Regras:
  - maiúsculas e minúsculas contam como a mesma letra ('A' e 'a' somam em 'a');
  - dígitos, espaços e sinais de pontuação são ignorados;
  - em caso de empate na maior frequência, devolva a letra que vem primeiro
    em ordem alfabética (ex.: entre 'a' e 'b' com mesma contagem, devolve 'a');
  - se não houver nenhuma letra ASCII no texto (incluindo string vazia),
    devolva ("", 0).
Use um array de tamanho fixo de 26 posições ([0] * 26) indexado por
ord(c) - ord('a'), sem usar dicionários ou conjuntos.

Exemplos:
    letra_mais_frequente("")             -> ("", 0)
    letra_mais_frequente("12345 !@#")    -> ("", 0)
    letra_mais_frequente("a")            -> ("a", 1)
    letra_mais_frequente("Banana")       -> ("a", 3)
    letra_mais_frequente("AbBa")         -> ("a", 2)
    letra_mais_frequente("zzzAAA")       -> ("a", 3)
    letra_mais_frequente("O Escriba!")   -> ("a", 1)

Restrições:
    0 <= len(texto) <= 100_000
    Considere apenas letras ASCII ('a'..'z' e 'A'..'Z').
    Use um array fixo de 26 posições e percurso manual para achar o máximo.
    Modo fundamentos: proibido dict, set, defaultdict, Counter, max(), min(),
    sum(), sorted(), map(), filter(), reduce(), re, itertools e texto.count().

Complexidade esperada:
    Tempo: O(n + 26) = O(n) — uma passada no texto e uma varredura nas 26
    posições do alfabeto.
    Espaço extra: O(26) = O(1) — array de tamanho fixo.
"""

from __future__ import annotations


def letra_mais_frequente(texto: str) -> tuple[str, int]:
    """Devolve (letra_minuscula, contagem) mais frequente em texto usando array fixo."""

    frequencias: list[int] = [0] * 26
    base: int = ord("a")
    for caractere in texto:
        minuscula: str = caractere.lower()
        if "a" <= minuscula <= "z":
            frequencias[ord(minuscula) - base] += 1

    melhor_indice: int = -1
    maior_contagem: int = 0
    for i in range(26):
        if frequencias[i] > maior_contagem:
            maior_contagem = frequencias[i]
            melhor_indice = i

    if melhor_indice == -1:
        return ("", 0)
    return (chr(base + melhor_indice), maior_contagem)
