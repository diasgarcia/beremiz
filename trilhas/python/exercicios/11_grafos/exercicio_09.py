"""Exercício 09 — Ordenação Topológica Completa (Algoritmo de Kahn)

Enunciado:
Dadas num_tarefas tarefas numeradas de 0 a num_tarefas - 1 e uma lista de
dependências (tarefa, pre) indicando que pre deve ser executada antes de
tarefa, implemente a função ordem_topologica(num_tarefas, dependencias), que
retorna uma lista contendo uma ordenação topológica válida de todas as tarefas.
Se existir alguma dependência circular (ciclo) que impeça concluir todas as
tarefas, retorne uma lista vazia [].
Para num_tarefas == 0, retorne [].

Exemplos:
    ordem_topologica(0, []) -> []
    ordem_topologica(2, [(1, 0)]) -> [0, 1]
    ordem_topologica(4, [(1, 0), (2, 0), (3, 1), (3, 2)]) -> [0, 1, 2, 3] (ou [0, 2, 1, 3])
    ordem_topologica(2, [(1, 0), (0, 1)]) -> []

Restrições:
    0 <= num_tarefas <= 50_000
    0 <= len(dependencias) <= 100_000
    0 <= tarefa, pre < num_tarefas.
    Qualquer ordenação topológica válida é aceita quando não há ciclos.
    Modo fundamentos: apenas biblioteca padrão do Python (sem bibliotecas externas).

Complexidade esperada:
    Tempo: O(V + E) — algoritmo de Kahn com fila collections.deque.
    Espaço extra: O(V + E) — lista de adjacência, graus de entrada e ordem final.
"""

from __future__ import annotations

from collections import deque


def _construir_grafo_dependencias(
    num_tarefas: int,
    dependencias: list[tuple[int, int]],
) -> tuple[list[list[int]], list[int]]:
    grafo: list[list[int]] = [[] for _ in range(num_tarefas)]
    grau_entrada = [0] * num_tarefas
    for tarefa, pre in dependencias:
        grafo[pre].append(tarefa)
        grau_entrada[tarefa] += 1
    return grafo, grau_entrada


def ordem_topologica(
    num_tarefas: int,
    dependencias: list[tuple[int, int]],
) -> list[int]:
    """Calcula uma ordenação topológica válida via Kahn ou [] se houver ciclo."""

    if num_tarefas <= 0:
        return []

    grafo, grau_entrada = _construir_grafo_dependencias(num_tarefas, dependencias)
    fila: deque[int] = deque(
        tarefa for tarefa in range(num_tarefas) if grau_entrada[tarefa] == 0
    )
    ordem: list[int] = []

    while fila:
        atual = fila.popleft()
        ordem.append(atual)
        for dependente in grafo[atual]:
            grau_entrada[dependente] -= 1
            if grau_entrada[dependente] == 0:
                fila.append(dependente)

    return ordem if len(ordem) == num_tarefas else []
