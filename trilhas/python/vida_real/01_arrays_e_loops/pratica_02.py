"""Prática 02 — Métricas de SLA de um Lote de Requisições

Enunciado:
O time de plataforma registrou a latência (em milissegundos) de um lote de
requisições de uma API e precisa saber como o serviço se saiu frente ao limite
de SLA acordado. Implemente a função metricas_sla(latencias, limite_ms), que
devolve um dicionário com as chaves exatas:
  total: quantidade total de requisições;
  media_ms: média aritmética das latências (0.0 se o lote estiver vazio);
  maxima_ms: maior latência do lote (0 se o lote estiver vazio);
  acima_do_limite: quantidade de requisições com latência ESTRITAMENTE maior
    que limite_ms (igual ao limite ainda está dentro do SLA);
  percentual_acima: percentual (0 a 100) de requisições acima do limite
    (0.0 se o lote estiver vazio).
Trate a lista recebida como somente leitura (não modifique a entrada).

Exemplos:
    metricas_sla([], 100)
        -> {"total": 0, "media_ms": 0.0, "maxima_ms": 0, "acima_do_limite": 0, "percentual_acima": 0.0}
    metricas_sla([50], 100)
        -> {"total": 1, "media_ms": 50.0, "maxima_ms": 50, "acima_do_limite": 0, "percentual_acima": 0.0}
    metricas_sla([100, 200, 300, 400], 250)
        -> {"total": 4, "media_ms": 250.0, "maxima_ms": 400, "acima_do_limite": 2, "percentual_acima": 50.0}
    metricas_sla([99, 100, 101, 100], 100)
        -> {"total": 4, "media_ms": 100.0, "maxima_ms": 101, "acima_do_limite": 1, "percentual_acima": 25.0}

Restrições:
    0 <= len(latencias) <= 200_000
    0 <= latencias[i] <= 10**9 e 0 <= limite_ms <= 10**9
    Não modifique a lista recebida.
    "acima do limite" significa latência estritamente maior que limite_ms.
    Devolva um dicionário com as chaves exatas: total, media_ms, maxima_ms,
    acima_do_limite e percentual_acima.
    Para lote vazio, devolva todas as métricas zeradas (0.0 nos campos float).
    Modo vida_real: a biblioteca padrão está liberada. Prefira as ferramentas
    idiomáticas da linguagem (sum, max, len, generator expressions,
    comprehensions, filter, map, reduce) em vez de reescrever laços manuais.

Complexidade esperada:
    Tempo: O(n) — somas, máximo e contagem em passadas lineares.
    Espaço extra: O(1) — acumuladores/generators sem listas intermediárias.
"""

from __future__ import annotations

def metricas_sla(latencias: list[int], limite_ms: int) -> dict[str, int | float]:
    """Devolve as métricas de SLA de um lote de latências (em ms)."""

    total = len(latencias)
    acima_do_limite = sum(1 for latencia in latencias if latencia > limite_ms)
    return {
        "total": total,
        "media_ms": sum(latencias) / total if total else 0.0,
        "maxima_ms": max(latencias, default=0),
        "acima_do_limite": acima_do_limite,
        "percentual_acima": (acima_do_limite * 100) / total if total else 0.0,
    }

