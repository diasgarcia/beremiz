"""Exercício 05 — Boss LeetCode #200: Número de Ilhas

Enunciado:
Dada uma matriz 2D grid composta apenas por "1" (terra) e "0" (água),
implemente a função contar_ilhas(grid), que retorna o número total de ilhas
(LeetCode #200 — Number of Islands).
Uma ilha é formada por células de terra conectadas horizontalmente ou
verticalmente (4 direções: cima, baixo, esquerda, direita) e cercadas por água
ou pelas bordas da matriz.
Não modifique o grid recebido (controle o que já foi explorado com uma matriz
ou conjunto de visitados). Para matriz vazia, devolva 0.

Exemplos:
    contar_ilhas([]) -> 0
    contar_ilhas([["0"]]) -> 0
    contar_ilhas([["1"]]) -> 1
    contar_ilhas([
        ["1", "1", "0", "0"],
        ["1", "1", "0", "0"],
        ["0", "0", "1", "0"],
        ["0", "0", "0", "1"],
    ]) -> 3

Restrições:
    0 <= linhas, colunas <= 300
    grid[r][c] é "0" ou "1".
    Não modifique o grid de entrada.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(L * C) — cada célula da matriz é visitada no máximo uma vez.
    Espaço extra: O(L * C) — marcação de visitados e fila/pilha da busca.
"""

from __future__ import annotations

from collections import deque

DIRECOES: tuple[tuple[int, int], ...] = ((-1, 0), (1, 0), (0, -1), (0, 1))


def _marcar_ilha(
    grid: list[list[str]],
    visitados: list[list[bool]],
    inicio_r: int,
    inicio_c: int,
) -> None:
    linhas = len(grid)
    colunas = len(grid[0])
    visitados[inicio_r][inicio_c] = True
    fila: deque[tuple[int, int]] = deque([(inicio_r, inicio_c)])

    while fila:
        r, c = fila.popleft()
        for dr, dc in DIRECOES:
            nr = r + dr
            nc = c + dc
            if 0 <= nr < linhas and 0 <= nc < colunas:
                if grid[nr][nc] == "1" and not visitados[nr][nc]:
                    visitados[nr][nc] = True
                    fila.append((nr, nc))


def contar_ilhas(grid: list[list[str]]) -> int:
    """Conta o número de ilhas conectadas em 4 direções no grid 2D."""

    if not grid or not grid[0]:
        return 0

    linhas = len(grid)
    colunas = len(grid[0])
    visitados = [[False] * colunas for _ in range(linhas)]
    ilhas = 0

    for r in range(linhas):
        for c in range(colunas):
            if grid[r][c] == "1" and not visitados[r][c]:
                ilhas += 1
                _marcar_ilha(grid, visitados, r, c)

    return ilhas
