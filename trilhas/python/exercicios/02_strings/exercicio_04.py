"""Exercício 04 — Reverse String (LeetCode 344)

Enunciado (adaptado do LeetCode 344):
Dada uma lista de caracteres s, inverta a lista no próprio local (in-place) e
devolva None. Após a chamada, s[i] deve ser igual ao caractere que antes
estava em s[len(s) - 1 - i]; a lista recebida deve ser modificada, sem criar
outra lista. Para lista vazia ou de um caractere, nada muda.
Use dois ponteiros: esquerda começa em 0 e direita em len(s) - 1; troque os
caracteres das extremidades e mova os ponteiros para dentro até se cruzarem.

Exemplos:
    s = ["h", "e", "l", "l", "o"]       -> reverse_string(s) devolve None e s vira ["o", "l", "l", "e", "h"]
    s = ["H", "a", "n", "n", "a", "h"]  -> reverse_string(s) devolve None e s vira ["h", "a", "n", "n", "a", "H"]
    s = ["a"]                           -> reverse_string(s) devolve None e s continua ["a"]
    s = []                              -> reverse_string(s) devolve None e s continua []

Restrições:
    0 <= len(s) <= 100_000
    s[i] é um caractere ASCII imprimível.
    Modifique a lista s no próprio local e devolva None.
    Não crie outra lista para devolver nem reatribua s; use trocas por
    atribuição dupla (s[i], s[j] = s[j], s[i]) entre as extremidades.
    Modo fundamentos: use laços manuais (while/for). Proibido sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e atalhos como s.reverse(), s[::-1], reversed() e list(reversed(s)).

Complexidade esperada:
    Tempo: O(n) — até n // 2 trocas.
    Espaço extra: O(1) — apenas dois índices (operação in-place).
"""

from __future__ import annotations


def reverse_string(s: list[str]) -> None:
    """Inverte a lista s no próprio local (in-place)."""

    esquerda: int = 0
    direita: int = len(s) - 1

    while esquerda < direita:
        s[esquerda], s[direita] = s[direita], s[esquerda]
        esquerda += 1
        direita -= 1
