"""Exercício 01 — O Censo do Escriba

Enunciado:
Antes de selar um manuscrito, o escriba precisa censar os caracteres do
texto: quantas vogais, quantas consoantes, quantos dígitos e quantos outros
caracteres (espaços, pontuação e símbolos) ele contém. Implemente a função
classificar_texto(texto), que percorre o texto caractere a caractere e
devolve a tupla (vogais, consoantes, digitos, outros).

Conte como vogais as letras a, e, i, o, u (maiúsculas ou minúsculas); como
consoantes as demais letras de a-z/A-Z (o y conta como consoante); como
dígitos os caracteres de 0 a 9; e como outros todo o restante. A entrada
contém apenas caracteres ASCII imprimíveis (sem acentos). Para o texto
vazio, devolva (0, 0, 0, 0).

Exemplos:
    classificar_texto("")                 -> (0, 0, 0, 0)
    classificar_texto("a")                -> (1, 0, 0, 0)
    classificar_texto("Caravana")         -> (4, 4, 0, 0)
    classificar_texto("AEIOUaeiou")       -> (10, 0, 0, 0)
    classificar_texto("Ola, mundo! 42?")  -> (4, 4, 2, 5)
    classificar_texto("Yy")               -> (0, 2, 0, 0)

Restrições:
    0 <= len(texto) <= 100_000
    texto contém apenas caracteres ASCII imprimíveis (sem acentos).
    Vogais: a, e, i, o, u (maiúsculas ou minúsculas). Consoantes: as demais
    letras de a-z/A-Z. Dígitos: 0-9. Outros: espaços, pontuação e símbolos.
    Percorra o texto com laço manual (for/while), caractere a caractere.
    Modo fundamentos: use laços manuais (for/while). Proibido sum(), min(),
    max(), sorted(), map(), filter(), reduce(), dict, set, Counter, re,
    itertools e funções prontas de agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n) — uma única passada pelo texto.
    Espaço extra: O(1) — apenas quatro contadores.
"""

from __future__ import annotations


def classificar_texto(texto: str) -> tuple[int, int, int, int]:
    """Classifica os caracteres de texto em vogais, consoantes, dígitos e outros."""

    vogais: int = 0
    consoantes: int = 0
    digitos: int = 0
    outros: int = 0
    for caractere in texto:
        c = caractere.lower()
        if ("a" <= c <= "z"):
            if c in "aeiou":
                vogais += 1
            else:
                consoantes += 1
        elif "0" <= c <= "9":
            digitos += 1
        else:
            outros += 1
    return vogais, consoantes, digitos, outros
