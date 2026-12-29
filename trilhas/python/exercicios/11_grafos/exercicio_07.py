"""Exercício 07 — Boss LeetCode #994: Laranjas Podres (BFS Multi-Origem)

Enunciado:
Dada uma matriz 2D grid onde cada célula pode ter um dos três valores:
  - 0: célula vazia;
  - 1: laranja fresca;
  - 2: laranja podre.
A cada minuto, qualquer laranja fresca adjacente em 4 direções (cima, baixo,
esquerda, direita) a uma laranja podre também apodrece.
Implemente a função tempo_apodrecimento(grid), que retorna o número mínimo de
minutos até que não reste nenhuma laranja fresca (LeetCode #994 — Rotting Oranges).
Se for impossível contaminar todas as laranjas frescas, retorne -1.
Se já não houver nenhuma laranja fresca no início, retorne 0.
Não modifique o grid recebido (trabalhe sobre uma cópia interna ou estrutura
auxiliar).

Exemplos:
    tempo_apodrecimento([[2, 1, 1], [1, 1, 0], [0, 1, 1]]) -> 4
    tempo_apodrecimento([[2, 1, 1], [0, 1, 1], [1, 0, 1]]) -> -1
    tempo_apodrecimento([[0, 2]]) -> 0

Restrições:
    0 <= linhas, colunas <= 300
    grid[r][c] pertence a {0, 1, 2}.
    Não modifique o grid original.
    Use BFS multi-origem com collections.deque (enfileire todas as podres iniciais
    antes de começar o loop de minutos).
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(L * C) — cada célula entra na fila no máximo uma vez.
    Espaço extra: O(L * C) — cópia de estado e fila da BFS.
"""

from __future__ import annotations

from collections import deque

DIRECOES: tuple[tuple[int, int], ...] = ((-1, 0), (1, 0), (0, -1), (0, 1))


def _inicializar_fila(
    estado: list[list[int]],
) -> tuple[deque[tuple[int, int]], int]:
    fila: deque[tuple[int, int]] = deque()
    frescas = 0
    for r, linha in enumerate(estado):
        for c, valor in enumerate(linha):
            if valor == 2:
                fila.append((r, c))
            elif valor == 1:
                frescas += 1
    return fila, frescas


def _expandir_minuto(
    estado: list[list[int]],
    fila: deque[tuple[int, int]],
) -> int:
    linhas = len(estado)
    colunas = len(estado[0])
    contaminadas = 0
    for _ in range(len(fila)):
        r, c = fila.popleft()
        for dr, dc in DIRECOES:
            nr = r + dr
            nc = c + dc
            if 0 <= nr < linhas and 0 <= nc < colunas and estado[nr][nc] == 1:
                estado[nr][nc] = 2
                fila.append((nr, nc))
                contaminadas += 1
    return contaminadas


def tempo_apodrecimento(grid: list[list[int]]) -> int:
    """Retorna minutos para apodrecer todas as laranjas frescas via BFS multi-origem."""

    if not grid or not grid[0]:
        return 0

    estado = [linha[:] for linha in grid]
    fila, frescas = _inicializar_fila(estado)
    minutos = 0

    while fila and frescas > 0:
        contaminadas = _expandir_minuto(estado, fila)
        if contaminadas > 0:
            frescas -= contaminadas
            minutos += 1

    return minutos if frescas == 0 else -1
