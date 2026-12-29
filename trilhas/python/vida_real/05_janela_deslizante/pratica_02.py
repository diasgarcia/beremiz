"""Prática 02 — Rate Limiter de Janela Deslizante por Usuário

Enunciado:
Um gateway de API controla o tráfego usando rate limiting de janela deslizante
por usuário: cada usuário pode ter no máximo limite requisições ACEITAS dentro
do intervalo de tempo (ts - janela_segundos, ts] (borda esquerda exclusiva,
borda direita inclusiva). Você recebe uma lista eventos já ordenada em ordem
não-decrescente de timestamp, onde cada item é (usuario, timestamp_s), além dos
inteiros janela_segundos e limite. Implemente a função
avaliar_requisicoes_rate_limit(eventos, janela_segundos, limite), que devolve
uma lista de booleanos do mesmo tamanho de eventos indicando True se a
requisição foi aceita e False se foi bloqueada. Requisições bloqueadas NÃO
entram no histórico do usuário. Se limite <= 0, todas são bloqueadas. Não
modifique a lista recebida.

Exemplos:
    avaliar_requisicoes_rate_limit([], 10, 2) -> []
    avaliar_requisicoes_rate_limit(
        [("ana", 1), ("ana", 2), ("ana", 5), ("ana", 11)],
        janela_segundos=10,
        limite=2,
    ) -> [True, True, False, True]
    avaliar_requisicoes_rate_limit(
        [("ana", 1), ("bob", 1), ("ana", 2), ("bob", 2)],
        janela_segundos=10,
        limite=1,
    ) -> [True, True, False, False]

Restrições:
    0 <= len(eventos) <= 200_000
    1 <= janela_segundos <= 10**9
    0 <= limite <= 200_000
    eventos está ordenada por timestamp em ordem não-decrescente.
    Não modifique a lista recebida.
    Modo vida_real: a biblioteca padrão está liberada. Utilize
    collections.defaultdict(collections.deque) e popleft() em O(1).

Complexidade esperada:
    Tempo: O(n) — cada timestamp aceito entra e sai do deque no máximo uma vez.
    Espaço extra: O(min(n, usuarios * limite)) — histórico ativo por usuário.
"""

from __future__ import annotations

from collections import defaultdict, deque


def avaliar_requisicoes_rate_limit(
    eventos: list[tuple[str, int]],
    janela_segundos: int,
    limite: int,
) -> list[bool]:
    """Avalia cada requisição com rate limiter de janela deslizante por usuário."""

    if limite <= 0:
        return [False] * len(eventos)
    historico: dict[str, deque[int]] = defaultdict(deque)
    decisoes: list[bool] = []
    for usuario, ts in eventos:
        fila = historico[usuario]
        corte = ts - janela_segundos
        while fila and fila[0] <= corte:
            fila.popleft()
        if len(fila) < limite:
            fila.append(ts)
            decisoes.append(True)
        else:
            decisoes.append(False)
    return decisoes
