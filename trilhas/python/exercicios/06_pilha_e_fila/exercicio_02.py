"""Exercício 02 — O Histórico de Desfazer

Enunciado:
Um escriba dita uma sequência de teclas registradas em uma string. Qualquer
caractere diferente de '#' é acrescentado ao final do texto; o caractere '#'
representa a tecla de apagar (desfaz o último caractere digitado, se houver).
Se '#' aparecer quando o texto estiver vazio, ele não tem efeito. Implemente a
função aplicar_teclas(digitacao), que devolve o texto final resultante.

Exemplos:
    aplicar_teclas("")            -> ""
    aplicar_teclas("###")         -> ""
    aplicar_teclas("ab#c")        -> "ac"
    aplicar_teclas("ab##")        -> ""
    aplicar_teclas("a##c#d")      -> "d"
    aplicar_teclas("beremiz")     -> "beremiz"

Restrições:
    0 <= len(digitacao) <= 100_000
    A string contém letras minúsculas, dígitos, espaços e '#'.
    Evite concatenação repetida de string em laço; use pilha de caracteres e
    monte a string final uma única vez.

Complexidade esperada:
    Tempo: O(n) — cada caractere entra e sai da pilha no máximo uma vez.
    Espaço extra: O(n) — pilha de caracteres resultantes.
"""

from __future__ import annotations


def aplicar_teclas(digitacao: str) -> str:
    """Processa teclas com '#' como backspace e devolve o texto final."""

    pilha: list[str] = []
    for caractere in digitacao:
        if caractere == "#":
            if pilha:
                pilha.pop()
        else:
            pilha.append(caractere)
    return "".join(pilha)
