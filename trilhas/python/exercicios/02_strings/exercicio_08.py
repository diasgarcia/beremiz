"""Exercício 08 — O Pergaminho Compactado

Enunciado:
Para economizar pergaminho, o escriba inventou uma forma de compactar os
trechos de letras repetidas: cada corrida (sequência maximal de caracteres
iguais e consecutivos) vira o caractere seguido da sua quantidade em
algarismos decimais. Implemente a função codificar_corridas(texto), que
devolve a NOVA string compactada:
  - "x" repetido 3 vezes seguidas vira "x3";
  - um caractere que aparece sozinho vira "x1";
  - texto vazio devolve "".
A comparação é sensível a caixa ('a' e 'A' são corridas diferentes).
Use uma variável sentinela para guardar o caractere da corrida atual
(inicializada com um valor que nunca é caractere, como "") e um contador da
corrida. Monte o resultado com uma lista de partes (append) e um único
"".join(partes) no final; não concatene strings no laço.

Exemplos:
    codificar_corridas("")           -> ""
    codificar_corridas("a")          -> "a1"
    codificar_corridas("aaa")        -> "a3"
    codificar_corridas("aaabbc")     -> "a3b2c1"
    codificar_corridas("abc")        -> "a1b1c1"
    codificar_corridas("aabbaa")     -> "a2b2a2"
    codificar_corridas("Aa")         -> "A1a1"
    codificar_corridas("aaaaaaaaaa") -> "a10"

Restrições:
    0 <= len(texto) <= 100_000
    texto contém apenas caracteres ASCII imprimíveis (sem acentos).
    Cada corrida é codificada como caractere + contagem decimal sem zeros à
    esquerda.
    Use sentinela + contador de corrida e lista de partes + join.
    Modo fundamentos: proibido itertools.groupby(), texto.count(), expressões
    regulares e também sum(), min(), max(), sorted(), map(), filter(),
    reduce(), dict, set, Counter, re, itertools e atalhos como texto[::-1].

Complexidade esperada:
    Tempo: O(n) — uma passada pelo texto.
    Espaço extra: O(n) — lista de partes e a nova string.
"""

from __future__ import annotations


def codificar_corridas(texto: str) -> str:
    """Devolve a codificação por corridas (run-length) de texto."""

    partes: list[str] = []
    atual: str = ""
    contagem: int = 0
    for caractere in texto:
        if caractere == atual:
            contagem += 1
            continue
        if atual:
            partes.append(f"{atual}{contagem}")
        atual = caractere
        contagem = 1
    if atual:
        partes.append(f"{atual}{contagem}")
    return "".join(partes)
