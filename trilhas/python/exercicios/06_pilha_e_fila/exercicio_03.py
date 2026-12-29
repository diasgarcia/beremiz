"""Exercício 03 — Valid Parentheses (LeetCode 20)

Enunciado (adaptado do LeetCode 20):
Dada uma string s contendo apenas os caracteres '(', ')', '{', '}', '[' e ']',
determine se a string de entrada é válida. Uma string é válida quando:
  - cada símbolo de abertura é fechado pelo mesmo tipo de símbolo;
  - os símbolos de abertura são fechados na ordem correta (LIFO);
  - cada símbolo de fechamento corresponde a uma abertura ainda aberta;
  - ao final da leitura, nenhuma abertura permanece sem fechamento.
Uma string vazia é considerada válida. Implemente a função is_valid(s).

Exemplos:
    is_valid("")         -> True
    is_valid("()")       -> True
    is_valid("()[]{}")   -> True
    is_valid("(]")       -> False
    is_valid("([)]")     -> False
    is_valid("{[]}")     -> True
    is_valid("(((")      -> False
    is_valid(")")        -> False

Restrições:
    0 <= len(s) <= 100_000
    s contém apenas os caracteres '()[]{}'.
    Verifique sempre se a pilha está vazia antes de remover o topo e confira
    se a pilha terminou vazia ao final.

Complexidade esperada:
    Tempo: O(n) — uma passada pela string.
    Espaço extra: O(n) — pilha com as aberturas pendentes.
"""

from __future__ import annotations


def is_valid(s: str) -> bool:
    """Verifica se todos os pares de parênteses, colchetes e chaves são válidos."""

    pares = {")": "(", "]": "[", "}": "{"}
    pilha: list[str] = []

    for caractere in s:
        if caractere in pares:
            if not pilha or pilha[-1] != pares[caractere]:
                return False
            pilha.pop()
        else:
            pilha.append(caractere)

    return not pilha
