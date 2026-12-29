"""Exercício 13 — Valid Palindrome (LeetCode 125)

Enunciado (adaptado do LeetCode 125):
Uma frase é um palíndromo se, após converter todas as letras maiúsculas para
minúsculas e remover todos os caracteres não alfanuméricos, ela for lida da
mesma forma de frente para trás e de trás para frente. Caracteres
alfanuméricos incluem letras ASCII ('a'..'z', 'A'..'Z') e dígitos ('0'..'9').
Implemente a função is_palindrome(s), que devolve True se s for um palíndromo
e False caso contrário.
Resolva comparando pelas extremidades com dois ponteiros (esquerda e direita)
em O(1) de espaço extra, pulando caracteres não alfanuméricos no caminho.

Exemplos:
    is_palindrome("A man, a plan, a canal: Panama") -> True
    is_palindrome("race a car")                     -> False
    is_palindrome(" ")                              -> True
    is_palindrome("")                               -> True
    is_palindrome("0P")                             -> False

Restrições:
    0 <= len(s) <= 200_000
    s consiste apenas de caracteres ASCII imprimíveis.
    Use comparação pelas extremidades com dois ponteiros em O(1) de memória
    extra (sem construir cópia invertida).
    Modo fundamentos: proibido s[::-1], reversed(), isalnum(), re, sum(),
    min(), max(), sorted(), map(), filter(), reduce(), dict, set, Counter e
    itertools.

Complexidade esperada:
    Tempo: O(n) — cada caractere é visitado no máximo uma vez.
    Espaço extra: O(1) — apenas dois índices.
"""

from __future__ import annotations


def _eh_alfanumerico(caractere: str) -> bool:
    """Informa se caractere é letra ou dígito ASCII."""

    minuscula: str = caractere.lower()
    return ("a" <= minuscula <= "z") or ("0" <= minuscula <= "9")


def is_palindrome(s: str) -> bool:
    """Devolve True se s for palíndromo considerando apenas alfanuméricos ASCII."""

    esquerda: int = 0
    direita: int = len(s) - 1
    while esquerda < direita:
        while esquerda < direita and not _eh_alfanumerico(s[esquerda]):
            esquerda += 1
        while esquerda < direita and not _eh_alfanumerico(s[direita]):
            direita -= 1
        if s[esquerda].lower() != s[direita].lower():
            return False
        esquerda += 1
        direita -= 1
    return True
