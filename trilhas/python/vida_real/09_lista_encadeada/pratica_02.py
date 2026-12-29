"""Prática 02 — Playlist Circular com deque

Enunciado:
Um reprodutor de áudio mantém uma playlist circular onde a faixa na frente
da fila é a faixa atual em reprodução. Implemente a função
controlar_playlist_circular(faixas, comandos) utilizando collections.deque
para executar os comandos na ordem recebida:
  - "atual": registra a faixa em reprodução no momento (ou None se a
    playlist estiver vazia);
  - "proximo": avança a playlist em 1 posição circular (rotate(-1));
  - "anterior": volta a playlist em 1 posição circular (rotate(1));
  - "remover": remove com segurança a faixa atual (popleft) — se a playlist
    estiver vazia, não faz nada;
  - "adicionar:<nome>": insere <nome> no final da fila circular (append).

Retorne uma lista contendo os resultados registrados a cada comando "atual".
Não modifique a lista faixas recebida.

Exemplos:
    controlar_playlist_circular(
        ["A", "B", "C"],
        ["atual", "proximo", "atual", "anterior", "anterior", "atual"],
    ) -> ["A", "B", "C"]

    controlar_playlist_circular(
        ["A", "B"],
        ["remover", "atual", "remover", "atual", "remover"],
    ) -> ["B", None]

Restrições:
    0 <= len(faixas) <= 10_000
    0 <= len(comandos) <= 50_000
    Modo vida_real: biblioteca padrão liberada (use collections.deque).

Complexidade esperada:
    Tempo: O(n + q), onde n = len(faixas) e q = len(comandos) (cada operação
    de deque custa O(1)).
    Espaço extra: O(n + q) para o deque e o histórico de consultas.
"""

from __future__ import annotations

from collections import deque


def _executar_comando(
    fila: deque[str],
    comando: str,
    historico: list[str | None],
) -> None:
    """Aplica um comando único sobre o deque da playlist circular."""

    if comando == "atual":
        historico.append(fila[0] if fila else None)
    elif comando == "proximo":
        fila.rotate(-1)
    elif comando == "anterior":
        fila.rotate(1)
    elif comando == "remover":
        if fila:
            fila.popleft()
    elif comando.startswith("adicionar:"):
        fila.append(comando[len("adicionar:") :])


def controlar_playlist_circular(
    faixas: list[str],
    comandos: list[str],
) -> list[str | None]:
    """Processa comandos de navegação e edição sobre uma playlist circular."""

    fila: deque[str] = deque(faixas)
    historico: list[str | None] = []
    for comando in comandos:
        _executar_comando(fila, comando, historico)
    return historico
