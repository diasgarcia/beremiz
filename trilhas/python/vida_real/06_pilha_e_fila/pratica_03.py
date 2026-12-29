"""Prática 03 — Despachante de Jobs por Prioridade

Enunciado:
Um worker de background recebe uma lista de eventos no formato
(acao, prioridade, nome):
  - ("ENFILEIRAR", prioridade, nome): coloca o job nome na fila de prioridade,
    onde números menores indicam maior urgência; em caso de empate na
    prioridade, o job que chegou primeiro deve sair primeiro (FIFO);
  - ("PROCESSAR", 0, ""): remove e executa o próximo job mais urgente,
    registrando seu nome na lista de saída (se a fila estiver vazia, não
    registra nada).
Implemente a função processar_jobs_prioridade(eventos), que devolve a lista
com os nomes dos jobs executados na ordem em que foram processados. Trate a
lista de entrada como somente leitura.

Exemplos:
    processar_jobs_prioridade([]) -> []
    processar_jobs_prioridade([("PROCESSAR", 0, "")]) -> []
    processar_jobs_prioridade([
        ("ENFILEIRAR", 3, "relatorio"),
        ("ENFILEIRAR", 1, "alerta"),
        ("ENFILEIRAR", 1, "backup"),
        ("PROCESSAR", 0, ""),
        ("PROCESSAR", 0, ""),
        ("PROCESSAR", 0, ""),
    ]) -> ["alerta", "backup", "relatorio"]

Restrições:
    0 <= len(eventos) <= 100_000
    -10**9 <= prioridade <= 10**9
    Não modifique a lista eventos recebida.
    Em empate de prioridade, preserve estritamente a ordem de chegada (FIFO).
    Modo vida_real: use o módulo heapq da biblioteca padrão.

Complexidade esperada:
    Tempo: O(n log n) — cada inserção ou remoção no heap custa O(log n).
    Espaço extra: O(n) — heap de jobs pendentes e lista de saída.
"""

from __future__ import annotations

import heapq


def processar_jobs_prioridade(eventos: list[tuple[str, int, str]]) -> list[str]:
    """Processa eventos de fila de prioridade com desempate FIFO usando heapq."""

    heap: list[tuple[int, int, str]] = []
    executados: list[str] = []
    sequencia = 0

    for acao, prioridade, nome in eventos:
        if acao == "ENFILEIRAR":
            heapq.heappush(heap, (prioridade, sequencia, nome))
            sequencia += 1
        elif heap:
            _, _, job = heapq.heappop(heap)
            executados.append(job)

    return executados
