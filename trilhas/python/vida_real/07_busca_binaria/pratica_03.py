"""Prática 03 — Janela de Logs por Timestamp

Enunciado:
Um serviço armazena eventos de log ordenados cronologicamente como uma lista
de tuplas (timestamp, mensagem), onde timestamps podem se repetir. Dado um
intervalo fechado [inicio, fim], implemente a função
buscar_eventos_no_intervalo(logs, inicio, fim), que devolve uma nova lista com
as mensagens (apenas as strings) de todos os eventos cujo timestamp satisfaz
inicio <= timestamp <= fim, preservando a ordem original. Se inicio > fim ou
não houver eventos na janela, devolva []. Trate a lista recebida como somente
leitura.

Exemplos:
    buscar_eventos_no_intervalo([], 100, 200) -> []
    buscar_eventos_no_intervalo(
        [(100, "boot"), (120, "auth"), (120, "query"), (150, "timeout"), (200, "ok")],
        120,
        150,
    ) -> ["auth", "query", "timeout"]
    buscar_eventos_no_intervalo([(100, "boot"), (200, "ok")], 120, 150) -> []

Restrições:
    0 <= len(logs) <= 100_000
    logs está ordenado em ordem não decrescente pelo primeiro elemento (timestamp).
    Não modifique a lista logs recebida.
    Modo vida_real: use bisect_left e bisect_right com key= para localizar as
    fronteiras da janela em O(log n) e extrair apenas os k eventos do intervalo.

Complexidade esperada:
    Tempo: O(log n + k) — busca das fronteiras em O(log n) e cópia dos k resultados.
    Espaço extra: O(k) — lista de mensagens retornadas.
"""

from __future__ import annotations

from bisect import bisect_left, bisect_right


def buscar_eventos_no_intervalo(
    logs: list[tuple[int, str]],
    inicio: int,
    fim: int,
) -> list[str]:
    """Devolve as mensagens de log com timestamp no intervalo fechado [inicio, fim]."""

    if not logs or inicio > fim:
        return []

    pos_inicio = bisect_left(logs, inicio, key=lambda item: item[0])
    pos_fim = bisect_right(logs, fim, key=lambda item: item[0])
    return [mensagem for _, mensagem in logs[pos_inicio:pos_fim]]
