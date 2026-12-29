"""Prática 03 — Alocação de Horários sem Conflitos

Enunciado:
Uma equipe precisa alocar horários para um conjunto de tarefas. Cada tarefa
possui uma lista de horários permitidos em opcoes_por_tarefa, e certos pares
de tarefas em conflitos não podem acontecer no mesmo horário (por exemplo,
compartilham a mesma sala ou a mesma pessoa responsável).

Implemente a função
alocar_horarios_sem_conflito(tarefas, opcoes_por_tarefa, conflitos), que
retorna um dicionário {tarefa: horario} representando a primeira alocação
válida encontrada respeitando a ordem de tarefas e de suas opções, ou None
se nenhuma alocação válida existir.

Exemplos:
    alocar_horarios_sem_conflito(
        ["A", "B"],
        {"A": ["09h", "10h"], "B": ["09h", "10h"]},
        [("A", "B")],
    ) -> {"A": "09h", "B": "10h"}

    alocar_horarios_sem_conflito(
        ["A", "B"],
        {"A": ["09h"], "B": ["09h"]},
        [("A", "B")],
    ) -> None

Restrições:
    0 <= len(tarefas) <= 15
    Cada conflito (u, v) é bidirecional (u não pode coincidir com v).
    Se tarefas for vazio, retorne {}.
    Se uma tarefa não tiver opções disponíveis, retorne None.
    Modo vida_real: biblioteca padrão liberada (defaultdict, set, any, etc.).

Complexidade esperada:
    Tempo: O(B^n) no pior caso (B = média de opções por tarefa), com poda
    imediata O(grau) via conjunto de vizinhos conflituosos.
    Espaço extra: O(n + m) para alocação, grafo de conflitos e pilha.
"""

from __future__ import annotations

from collections import defaultdict


def _montar_grafo_conflitos(
    conflitos: list[tuple[str, str]],
) -> dict[str, set[str]]:
    """Constrói mapa bidirecional de conflitos entre tarefas."""

    vizinhos: dict[str, set[str]] = defaultdict(set)
    for tarefa_a, tarefa_b in conflitos:
        vizinhos[tarefa_a].add(tarefa_b)
        vizinhos[tarefa_b].add(tarefa_a)
    return vizinhos


def _conflita(
    tarefa: str,
    horario: str,
    alocacao: dict[str, str],
    vizinhos: dict[str, set[str]],
) -> bool:
    """Verifica se algum vizinho já alocado ocupa o mesmo horário."""

    return any(alocacao.get(vizinho) == horario for vizinho in vizinhos[tarefa])


def alocar_horarios_sem_conflito(
    tarefas: list[str],
    opcoes_por_tarefa: dict[str, list[str]],
    conflitos: list[tuple[str, str]],
) -> dict[str, str] | None:
    """Encontra a primeira alocação de horários sem conflitos ou None."""

    vizinhos = _montar_grafo_conflitos(conflitos)
    alocacao: dict[str, str] = {}

    def resolver(indice: int) -> bool:
        if indice == len(tarefas):
            return True
        tarefa = tarefas[indice]
        for horario in opcoes_por_tarefa.get(tarefa, ()):
            if _conflita(tarefa, horario, alocacao, vizinhos):
                continue
            alocacao[tarefa] = horario
            if resolver(indice + 1):
                return True
            del alocacao[tarefa]
        return False

    return alocacao if resolver(0) else None
