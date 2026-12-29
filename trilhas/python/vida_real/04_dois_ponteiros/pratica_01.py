"""Prática 01 — Merge Estável de Logs por Timestamp

Enunciado:
Dois serviços produzem fluxos de eventos já ordenados por timestamp inteiro
(em milissegundos), onde cada item é uma tupla (timestamp, mensagem).
Implemente a função mesclar_logs_por_timestamp(logs_a, logs_b), que devolve
uma nova lista com todos os eventos mesclados em ordem não-decrescente de
timestamp, preservando a estabilidade: quando dois eventos têm o mesmo
timestamp, todos os de logs_a devem aparecer antes dos de logs_b, mantendo
também a ordem interna original de cada fluxo. Não modifique as listas
recebidas.

Exemplos:
    mesclar_logs_por_timestamp([], []) -> []
    mesclar_logs_por_timestamp(
        [(100, "auth:ok"), (120, "db:query")],
        [(100, "api:req"), (110, "cache:hit")],
    ) -> [
        (100, "auth:ok"),
        (100, "api:req"),
        (110, "cache:hit"),
        (120, "db:query"),
    ]

Restrições:
    0 <= len(logs_a), len(logs_b) <= 100_000
    logs_a e logs_b já estão ordenadas por timestamp (primeiro elemento).
    Não modifique logs_a nem logs_b.
    Em empate de timestamp, preserve logs_a antes de logs_b.
    Modo vida_real: a biblioteca padrão está liberada. Prefira heapq.merge
    com argumento key em vez de reordenar toda a lista combinada.

Complexidade esperada:
    Tempo: O(n + m) — mesclagem linear de duas sequências já ordenadas.
    Espaço extra: O(n + m) — lista final materializada.
"""

from __future__ import annotations

import heapq


def mesclar_logs_por_timestamp(
    logs_a: list[tuple[int, str]],
    logs_b: list[tuple[int, str]],
) -> list[tuple[int, str]]:
    """Mescla dois fluxos de logs ordenados mantendo estabilidade via heapq.merge."""

    return list(heapq.merge(logs_a, logs_b, key=lambda item: item[0]))
