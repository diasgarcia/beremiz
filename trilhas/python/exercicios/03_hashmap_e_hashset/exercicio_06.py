"""Exercício 06 — O Primeiro Mensageiro Único

Enunciado:
Em uma sequência de códigos de mensageiros representados por caracteres em
uma string, encontre o primeiro caractere que aparece exatamente uma única
vez em todo o texto. Implemente a função primeiro_unico(texto), que devolve o
índice (base 0) desse primeiro caractere único, ou -1 se todos os caracteres
se repetirem (ou se a string estiver vazia).
Use a técnica de duas passagens:
  1. conte a frequência de cada caractere em um dict;
  2. percorra texto novamente na ordem original e devolva o primeiro índice
     cuja frequência seja 1.

Exemplos:
    primeiro_unico("")             -> -1
    primeiro_unico("a")            -> 0
    primeiro_unico("beremiz")      -> 0
    primeiro_unico("arara")        -> -1
    primeiro_unico("aabbcdde")     -> 4
    primeiro_unico("Aa")           -> 0

Restrições:
    0 <= len(texto) <= 100_000
    A comparação é sensível a caixa ('A' e 'a' são distintos).
    Devolva o menor índice com frequência 1, ou -1 se não existir.
    Modo fundamentos: use dict nativo em duas passagens; proibido
    collections.Counter, texto.count(), sorted(), .sort() e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(n) — duas passadas lineares pelo texto.
    Espaço extra: O(k), onde k é a quantidade de caracteres distintos.
"""

from __future__ import annotations


def primeiro_unico(texto: str) -> int:
    """Devolve o índice do primeiro caractere que ocorre uma única vez, ou -1."""

    frequencias: dict[str, int] = {}
    for caractere in texto:
        frequencias[caractere] = frequencias.get(caractere, 0) + 1
    for indice, caractere in enumerate(texto):
        if frequencias[caractere] == 1:
            return indice
    return -1
