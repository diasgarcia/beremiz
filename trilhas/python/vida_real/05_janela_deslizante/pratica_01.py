"""Prática 01 — Média Móvel de Séries Temporais

Enunciado:
Um painel de observabilidade precisa suavizar séries temporais de vendas
diárias ou métricas de CPU calculando a média móvel sobre uma janela fixa de
largura janela (por exemplo, 7 dias). Implemente a função
media_movel(leituras, janela), que devolve uma nova lista contendo a média
aritmética de cada janela contígua de tamanho janela, arredondada para 4 casas
decimais com round(..., 4). Se janela <= 0 ou janela > len(leituras)
(incluindo lista vazia), devolva []. Não modifique a lista recebida.

Exemplos:
    media_movel([], 7)                            -> []
    media_movel([10.0, 20.0], 3)                  -> []
    media_movel([10.0, 20.0, 30.0, 40.0], 2)      -> [15.0, 25.0, 35.0]
    media_movel([1.0, 2.0, 3.0], 3)               -> [2.0]
    media_movel([10.0, 12.0, 14.0], 1)            -> [10.0, 12.0, 14.0]

Restrições:
    0 <= len(leituras) <= 200_000
    -10**9 <= leituras[i] <= 10**9
    Não modifique a lista recebida.
    Arredonde cada média com round(..., 4).
    Modo vida_real: a biblioteca padrão está liberada. Utilize
    collections.deque(maxlen=janela), itertools.islice e statistics.fmean.

Complexidade esperada:
    Tempo: O(n * janela) no geral; O(n) para janelas fixas típicas (ex.: 7 dias).
    Espaço extra: O(janela) para o buffer circular (além da lista de saída).
"""

from __future__ import annotations

from collections import deque
from itertools import islice
from statistics import fmean


def media_movel(leituras: list[float], janela: int) -> list[float]:
    """Calcula a média móvel de tamanho janela usando deque(maxlen), islice e fmean."""

    if janela <= 0 or janela > len(leituras):
        return []
    iterador = iter(leituras)
    buffer: deque[float] = deque(islice(iterador, janela), maxlen=janela)
    medias: list[float] = [round(fmean(buffer), 4)]
    for valor in iterador:
        buffer.append(valor)
        medias.append(round(fmean(buffer), 4))
    return medias
