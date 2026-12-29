"""Exercício 09 — A Janela da Fonte

Enunciado:
Um servidor registra os instantes de chegada (em milissegundos, em ordem não
decrescente) de cada requisição recebida em uma lista tempos. Para cada
requisição no instante t, queremos saber quantas requisições (incluindo ela
mesma) chegaram no intervalo fechado [t - janela, t]. Implemente a função
contar_requisicoes_recentes(tempos, janela), devolvendo uma lista com essa
contagem para cada posição de tempos. Use uma fila FIFO real (collections.deque)
para descartar timestamps expirados em O(1) pela frente, sem usar list.pop(0).
Trate a lista de entrada como somente leitura.

Exemplos:
    contar_requisicoes_recentes([], 3000)                  -> []
    contar_requisicoes_recentes([100], 3000)               -> [1]
    contar_requisicoes_recentes([1, 100, 3001, 3002], 3000) -> [1, 2, 3, 3]
    contar_requisicoes_recentes([10, 10, 10], 0)           -> [1, 2, 3]
    contar_requisicoes_recentes([10, 20, 30], 5)           -> [1, 1, 1]

Restrições:
    0 <= len(tempos) <= 100_000
    0 <= janela <= 10**9
    tempos está ordenado em ordem não decrescente (0 <= tempos[i] <= 10**9).
    Não modifique a lista tempos recebida.
    Use collections.deque para garantir remoção O(1) no início da fila.

Complexidade esperada:
    Tempo: O(n) — cada timestamp entra e sai da fila no máximo uma vez.
    Espaço extra: O(n) — fila dos timestamps ativos e lista de saída.
"""

from __future__ import annotations

from collections import deque


def contar_requisicoes_recentes(tempos: list[int], janela: int) -> list[int]:
    """Para cada instante t, devolve quantos registros caem em [t - janela, t]."""

    fila: deque[int] = deque()
    contagens: list[int] = []

    for tempo in tempos:
        fila.append(tempo)
        limite_minimo = tempo - janela
        while fila and fila[0] < limite_minimo:
            fila.popleft()
        contagens.append(len(fila))

    return contagens
