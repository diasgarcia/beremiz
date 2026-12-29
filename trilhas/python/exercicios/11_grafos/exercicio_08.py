"""Exercício 08 — Boss LeetCode #207: Cronograma de Cursos (Detecção de Ciclo)

Enunciado:
Você precisa concluir num_cursos cursos numerados de 0 a num_cursos - 1. Alguns
cursos possuem pré-requisitos dados na lista pre_requisitos, onde cada par
(curso, pre) significa que você deve concluir pre antes de cursar curso.
Implemente a função pode_concluir_cursos(num_cursos, pre_requisitos), que
retorna True se for possível concluir todos os cursos e False caso exista
alguma dependência circular (LeetCode #207 — Course Schedule).
Use o algoritmo de Kahn (lista de adjacência + vetor de grau de entrada +
collections.deque).

Exemplos:
    pode_concluir_cursos(0, []) -> True
    pode_concluir_cursos(2, [(1, 0)]) -> True
    pode_concluir_cursos(2, [(1, 0), (0, 1)]) -> False
    pode_concluir_cursos(4, [(1, 0), (2, 1), (3, 2)]) -> True

Restrições:
    0 <= num_cursos <= 50_000
    0 <= len(pre_requisitos) <= 100_000
    0 <= curso, pre < num_cursos.
    Pode haver auto-laços (curso == pre), que formam ciclo de tamanho 1.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(V + E) — cada curso e cada pré-requisito são processados uma vez.
    Espaço extra: O(V + E) — lista de adjacência, graus de entrada e fila.
"""

from __future__ import annotations

from collections import deque


def _montar_dependencias(
    num_cursos: int,
    pre_requisitos: list[tuple[int, int]],
) -> tuple[list[list[int]], list[int]]:
    grafo: list[list[int]] = [[] for _ in range(num_cursos)]
    grau_entrada = [0] * num_cursos
    for curso, pre in pre_requisitos:
        grafo[pre].append(curso)
        grau_entrada[curso] += 1
    return grafo, grau_entrada


def pode_concluir_cursos(
    num_cursos: int,
    pre_requisitos: list[tuple[int, int]],
) -> bool:
    """Determina via algoritmo de Kahn se todos os cursos podem ser concluídos."""

    if num_cursos <= 0:
        return True

    grafo, grau_entrada = _montar_dependencias(num_cursos, pre_requisitos)
    fila: deque[int] = deque(
        curso for curso in range(num_cursos) if grau_entrada[curso] == 0
    )
    concluidos = 0

    while fila:
        atual = fila.popleft()
        concluidos += 1
        for dependente in grafo[atual]:
            grau_entrada[dependente] -= 1
            if grau_entrada[dependente] == 0:
                fila.append(dependente)

    return concluidos == num_cursos
