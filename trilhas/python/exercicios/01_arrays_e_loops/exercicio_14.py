"""Exercício 14 — O Mapa da Caravana

Enunciado:
O mapa da caravana é uma matriz retangular de inteiros: cada linha é uma
fileira de fardos e cada coluna é uma posição na fila. Implemente a função
somas_linhas_e_colunas(matriz), que devolve uma tupla com duas listas novas:
(1) a soma de cada linha, na ordem das linhas; (2) a soma de cada coluna, na
ordem das colunas. Trate a matriz recebida como somente leitura (não modifique
linhas nem a matriz). Para matriz vazia (0 linhas), devolva ([], []). Percorra
a matriz com laços manuais (for ou while), usando índices quando precisar
andar por coluna.

Exemplos:
    somas_linhas_e_colunas([])                       -> ([], [])
    somas_linhas_e_colunas([[5]])                    -> ([5], [5])
    somas_linhas_e_colunas([[1, 2, 3]])              -> ([6], [1, 2, 3])
    somas_linhas_e_colunas([[1], [2], [3]])          -> ([1, 2, 3], [6])
    somas_linhas_e_colunas([[1, 2], [3, 4]])         -> ([3, 7], [4, 6])
    somas_linhas_e_colunas([[1, 2, 3], [3, 2, 1]])   -> ([6, 6], [4, 4, 4])
    somas_linhas_e_colunas([[1, 5], [7, 3], [3, 5]]) -> ([6, 10, 8], [11, 13])

Restrições:
    0 <= número de linhas <= 100_000
    A matriz é retangular: todas as linhas têm o mesmo número de colunas.
    -10**9 <= matriz[i][j] <= 10**9
    Não modifique a matriz recebida (nem as linhas internas).
    Devolva (somas_das_linhas, somas_das_colunas) como duas listas novas.
    Para matriz vazia (0 linhas), devolva ([], []).
    Não acesse len(matriz[0]) antes de verificar que a matriz não está vazia.
    Use laços manuais (for ou while); para percorrer colunas, use índices.
    Modo fundamentos: proibido sum(), min(), max(), sorted(), map(), filter(),
    reduce(), dict, set, Counter, re, itertools e funções prontas de
    agregação da biblioteca padrão.

Complexidade esperada:
    Tempo: O(L x C) — L linhas por C colunas (cada célula visitada duas vezes).
    Espaço extra: O(L + C) — as duas listas de somas.
"""

from __future__ import annotations


def somas_linhas_e_colunas(matriz: list[list[int]]) -> tuple[list[int], list[int]]:
    """Devolve (soma de cada linha, soma de cada coluna) da matriz."""

    num_linhas = len(matriz)
    if num_linhas == 0:
        return [], []
    num_colunas = len(matriz[0])
    somas_linhas: list[int] = []
    for i in range(num_linhas):
        soma_linha = 0
        for j in range(num_colunas):
            soma_linha += matriz[i][j]
        somas_linhas.append(soma_linha)
    somas_colunas: list[int] = []
    for j in range(num_colunas):
        soma_coluna = 0
        for i in range(num_linhas):
            soma_coluna += matriz[i][j]
        somas_colunas.append(soma_coluna)
    return somas_linhas, somas_colunas
