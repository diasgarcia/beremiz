"""Exercício 06 — Busca na Tabela do Califa

Enunciado:
Você recebe uma matriz retangular m x n de inteiros com duas propriedades:
  1. cada linha está ordenada em ordem crescente;
  2. o primeiro inteiro de cada linha é estritamente maior que o último inteiro
     da linha anterior.
Implemente a função buscar_matriz_ordenada(matriz, alvo), que devolve True se
alvo estiver na matriz e False caso contrário. Resolva em tempo O(log(m * n))
mapeando o índice linear da busca binária para coordenadas (linha, coluna), sem
achatar a matriz em uma nova lista. Trate a matriz como somente leitura.

Exemplos:
    buscar_matriz_ordenada([], 3) -> False
    buscar_matriz_ordenada([[]], 3) -> False
    buscar_matriz_ordenada([[5]], 5) -> True
    buscar_matriz_ordenada([[1, 3, 5, 7], [10, 11, 16, 20], [23, 30, 34, 60]], 3)  -> True
    buscar_matriz_ordenada([[1, 3, 5, 7], [10, 11, 16, 20], [23, 30, 34, 60]], 13) -> False

Restrições:
    0 <= m, n <= 1_000
    -10**9 <= matriz[i][j], alvo <= 10**9
    Não modifique a matriz recebida e não copie todos os elementos para 1D.
    Trate matriz vazia ([]) e matriz com linhas vazias ([[]]).
    Modo fundamentos: proibido usar busca binária pronta da biblioteca padrão.

Complexidade esperada:
    Tempo: O(log(m * n)) — busca binária direta sobre os m * n elementos.
    Espaço extra: O(1) — apenas índices e dimensões.
"""

from __future__ import annotations


def buscar_matriz_ordenada(matriz: list[list[int]], alvo: int) -> bool:
    """Verifica se alvo existe na matriz globalmente ordenada em O(log(m * n))."""

    if not matriz or not matriz[0]:
        return False

    num_linhas = len(matriz)
    num_colunas = len(matriz[0])
    esq = 0
    direita = num_linhas * num_colunas - 1

    while esq <= direita:
        meio = esq + (direita - esq) // 2
        valor = matriz[meio // num_colunas][meio % num_colunas]
        if valor == alvo:
            return True
        if valor < alvo:
            esq = meio + 1
        else:
            direita = meio - 1

    return False
