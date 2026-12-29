"""Prática 02 — Menor Rota entre Microserviços (BFS com Reconstrução)

Enunciado:
Em uma malha de microserviços com conexões bidirecionais representadas por
pares (servico_a, servico_b), implemente a função
menor_rota_servicos(conexoes, origem, destino), que devolve a menor sequência
de serviços [origem, ..., destino] ligando origem a destino (em número de
saltos).
Se origem == destino, devolva [origem].
Se destino não for alcançável a partir de origem, devolva [].
Use collections.defaultdict(list) para o grafo, collections.deque para a BFS e
um dicionário anterior (pai) para reconstruir o caminho sem copiar listas
dentro da fila.

Exemplos:
    menor_rota_servicos([], "auth", "auth") -> ["auth"]
    menor_rota_servicos([], "auth", "billing") -> []
    menor_rota_servicos(
        [("gateway", "auth"), ("auth", "users"), ("gateway", "users")],
        "gateway",
        "users",
    ) -> ["gateway", "users"]

Restrições:
    0 <= len(conexoes) <= 50_000
    Pode haver ciclos, auto-conexões e componentes desconexos.
    Não modifique a lista de conexões recebida.
    Modo vida_real: biblioteca padrão liberada (defaultdict, deque).

Complexidade esperada:
    Tempo: O(V + E) — BFS linear + reconstrução linear do caminho.
    Espaço extra: O(V + E) — grafo de adjacência, fila e mapa de predecessores.
"""

from __future__ import annotations

from collections import defaultdict, deque


def _reconstruir_caminho(
    anterior: dict[str, str | None],
    destino: str,
) -> list[str]:
    caminho: list[str] = []
    cursor: str | None = destino
    while cursor is not None:
        caminho.append(cursor)
        cursor = anterior[cursor]
    caminho.reverse()
    return caminho


def menor_rota_servicos(
    conexoes: list[tuple[str, str]],
    origem: str,
    destino: str,
) -> list[str]:
    """Encontra o menor caminho entre origem e destino na rede de serviços."""

    if origem == destino:
        return [origem]

    grafo: defaultdict[str, list[str]] = defaultdict(list)
    for a, b in conexoes:
        grafo[a].append(b)
        if a != b:
            grafo[b].append(a)

    if origem not in grafo or destino not in grafo:
        return []

    anterior: dict[str, str | None] = {origem: None}
    fila: deque[str] = deque([origem])

    while fila:
        atual = fila.popleft()
        for vizinho in grafo[atual]:
            if vizinho not in anterior:
                anterior[vizinho] = atual
                if vizinho == destino:
                    return _reconstruir_caminho(anterior, destino)
                fila.append(vizinho)

    return []
