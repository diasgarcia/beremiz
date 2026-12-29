"""Prática 03 — Buffer de Alta Frequência nas Pontas com deque

Enunciado:
Em pipelines de eventos e filas de tarefas prioritárias, chegam milhares de
inserções e remoções tanto no início quanto no fim da sequência. Com list
comum, insert(0, x) e pop(0) custam O(n) cada e degradam o fluxo para O(n^2).

Implemente a função aplicar_edicoes_inicio_e_fim(inicial, eventos) usando
collections.deque para executar todos os eventos em tempo O(1) por edição
de ponta e devolver a lista final de inteiros:
  - ("inicio", valor): insere valor no início (appendleft);
  - ("fim", valor): insere valor no fim (append);
  - ("remover_inicio", 0): remove do início se não estiver vazio (popleft);
  - ("remover_fim", 0): remove do fim se não estiver vazio (pop);
  - ("rotacionar", passos): rotaciona o buffer em passos posições (rotate).

Não modifique a lista inicial recebida.

Exemplos:
    aplicar_edicoes_inicio_e_fim([2, 3], [("inicio", 1), ("fim", 4)])
        -> [1, 2, 3, 4]
    aplicar_edicoes_inicio_e_fim([1, 2, 3], [("rotacionar", 1), ("remover_fim", 0)])
        -> [3, 1]
    aplicar_edicoes_inicio_e_fim([], [("remover_inicio", 0), ("inicio", 9)])
        -> [9]

Restrições:
    0 <= len(inicial) <= 50_000
    0 <= len(eventos) <= 50_000
    Não modifique a lista inicial recebida.
    Modo vida_real: biblioteca padrão liberada (use collections.deque).

Complexidade esperada:
    Tempo: O(n + q) para inserções/remoções nas pontas (O(|passos|) em rotate).
    Espaço extra: O(n + q) no pior caso para armazenar o deque resultante.
"""

from __future__ import annotations

from collections import deque


def _aplicar_evento(fila: deque[int], tipo: str, valor: int) -> None:
    """Executa um evento único sobre o buffer deque."""

    if tipo == "inicio":
        fila.appendleft(valor)
    elif tipo == "fim":
        fila.append(valor)
    elif tipo == "remover_inicio" and fila:
        fila.popleft()
    elif tipo == "remover_fim" and fila:
        fila.pop()
    elif tipo == "rotacionar":
        fila.rotate(valor)


def aplicar_edicoes_inicio_e_fim(
    inicial: list[int],
    eventos: list[tuple[str, int]],
) -> list[int]:
    """Aplica edições nas extremidades e rotações sobre o buffer inicial."""

    fila: deque[int] = deque(inicial)
    for tipo, valor in eventos:
        _aplicar_evento(fila, tipo, valor)
    return list(fila)
