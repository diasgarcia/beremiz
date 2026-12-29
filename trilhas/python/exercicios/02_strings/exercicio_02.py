"""Exercício 02 — O Pergaminho Sem Vogais

Enunciado:
Para economizar tinta ao copiar um manuscrito, o escriba decidiu registrar
apenas as letras que não são vogais, mantendo espaços, dígitos e pontuação
na ordem original. Implemente a função remover_vogais(texto), que devolve
uma NOVA string formada pelos caracteres de texto que NÃO são vogais (a, e,
i, o, u, maiúsculas ou minúsculas). Todos os demais caracteres — consoantes
(inclusive y), dígitos, espaços e símbolos — devem ser preservados na mesma
ordem. Para o texto vazio, devolva "".

Construa o resultado com uma lista de partes (append) e um único
"".join(partes) no final; não concatene strings dentro do laço.

Exemplos:
    remover_vogais("")             -> ""
    remover_vogais("a")            -> ""
    remover_vogais("Caravana")     -> "Crvn"
    remover_vogais("Ola, mundo!")  -> "l, mnd!"
    remover_vogais("BANANA")       -> "BNN"
    remover_vogais("Yy")           -> "Yy"
    remover_vogais("12345")        -> "12345"

Restrições:
    0 <= len(texto) <= 100_000
    texto contém apenas caracteres ASCII imprimíveis (sem acentos).
    Vogais: a, e, i, o, u (maiúsculas ou minúsculas). O y NÃO é vogal.
    Preserve todos os demais caracteres (espaços, dígitos, pontuação) na
    ordem original.
    Percorra o texto com laço manual (for/while), caractere a caractere.
    Acumule as partes em uma lista com append e finalize com um único
    "".join(partes). Não use resultado += caractere dentro do laço.
    Modo fundamentos: proibido sum(), min(), max(), sorted(), map(),
    filter(), reduce(), dict, set, Counter, re, itertools e atalhos prontos
    de string como replace(), translate() e s[::-1].

Complexidade esperada:
    Tempo: O(n) — uma passada pelo texto.
    Espaço extra: O(n) — a lista de partes e a nova string.
"""

from __future__ import annotations


def remover_vogais(texto: str) -> str:
    """Devolve uma nova string com texto sem vogais, preservando a ordem."""

    partes: list[str] = []
    for caractere in texto:
        if caractere.lower() not in "aeiou":
            partes.append(caractere)
    return "".join(partes)
