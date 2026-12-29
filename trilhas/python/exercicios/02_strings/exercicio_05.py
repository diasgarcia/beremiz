"""Exercício 05 — O Trecho Procurado

Enunciado:
O escriba precisa encontrar no manuscrito a primeira ocorrência de um trecho
alvo (a agulha) e recortar exatamente esse pedaço. Implemente a função
buscar_e_extrair(texto, alvo), que devolve a tupla (indice, trecho):
  indice: posição da primeira ocorrência de alvo em texto, ou -1 se não houver;
  trecho: a fatia extraída de texto no ponto encontrado, isto é,
          texto[indice : indice + len(alvo)], ou "" quando não encontrado.
A busca é sensível a maiúsculas/minúsculas. Se len(alvo) > len(texto), não há
ocorrência. Percorra as posições iniciais com um laço manual e compare os
caracteres com um laço interno; ao confirmar a ocorrência, extraia a fatia
com fatiamento (slice). Não use atalhos prontos de busca.

Exemplos:
    buscar_e_extrair("Caravana", "rav")     -> (2, "rav")
    buscar_e_extrair("Caravana", "Car")     -> (0, "Car")
    buscar_e_extrair("Caravana", "ana")     -> (5, "ana")
    buscar_e_extrair("Caravana", "xyz")     -> (-1, "")
    buscar_e_extrair("abracadabra", "cad")  -> (4, "cad")
    buscar_e_extrair("aaaaa", "aaa")        -> (0, "aaa")
    buscar_e_extrair("abc", "abcd")         -> (-1, "")
    buscar_e_extrair("ABC", "bc")           -> (-1, "")

Restrições:
    0 <= len(texto) <= 100_000
    1 <= len(alvo) <= 100_000
    texto e alvo contêm apenas caracteres ASCII imprimíveis (sem acentos).
    A comparação diferencia maiúsculas de minúsculas.
    Use laços manuais aninhados: um laço para as posições iniciais e outro
    para conferir caractere a caractere; extraia a fatia encontrada com
    fatiamento texto[i : i + len(alvo)].
    Modo fundamentos: proibido alvo in texto, texto.find(), texto.index(),
    texto.count(), texto.startswith(), texto.endswith(), expressões regulares
    e também sum(), min(), max(), sorted(), map(), filter(), reduce(), dict,
    set, Counter, re, itertools e atalhos como texto[::-1].

Complexidade esperada:
    Tempo: O(n * m) no pior caso (n = len(texto), m = len(alvo)).
    Espaço extra: O(1) além do trecho devolvido (a fatia tem tamanho m).
"""

from __future__ import annotations


def buscar_e_extrair(texto: str, alvo: str) -> tuple[int, str]:
    """Devolve (indice, trecho) da primeira ocorrência de alvo em texto."""

    n: int = len(texto)
    m: int = len(alvo)
    for i in range(n - m + 1):
        for j in range(m):
            if texto[i + j] != alvo[j]:
                break
        else:
            return i, texto[i : i + m]
    return -1, ""
