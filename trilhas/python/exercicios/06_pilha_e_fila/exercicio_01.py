"""Exercício 01 — O Escriba e a Pilha de Pergaminhos

Enunciado:
O escriba organiza pergaminhos numerados em uma única pilha sobre a mesa e
executa uma lista de comandos em ordem:
  - "PUSH x": coloca o inteiro x no topo da pilha;
  - "POP": remove o pergaminho do topo (se a pilha estiver vazia, não faz nada);
  - "PEEK": consulta o pergaminho do topo sem removê-lo e registra o valor na
    lista de respostas (ou None, se a pilha estiver vazia).
Implemente a função simular_pilha(comandos), que processa todos os comandos e
devolve a lista com os resultados de cada comando "PEEK", na ordem em que
foram executados. Trate a lista de comandos como somente leitura.

Exemplos:
    simular_pilha([]) -> []
    simular_pilha(["PEEK", "POP", "PEEK"]) -> [None, None]
    simular_pilha(["PUSH 10", "PUSH 20", "PEEK", "POP", "PEEK"]) -> [20, 10]
    simular_pilha(["PUSH -5", "POP", "PEEK", "PUSH 7", "PEEK"]) -> [None, 7]

Restrições:
    0 <= len(comandos) <= 100_000
    Cada comando é exatamente "PUSH x" (x inteiro), "POP" ou "PEEK".
    -10**9 <= x <= 10**9
    Não modifique a lista de entrada.
    Trate sempre a pilha vazia antes de consultar o topo ou remover.

Complexidade esperada:
    Tempo: O(n) — cada comando é processado em O(1).
    Espaço extra: O(n) — armazenamento da pilha e das respostas.
"""

from __future__ import annotations


def simular_pilha(comandos: list[str]) -> list[int | None]:
    """Processa comandos PUSH, POP e PEEK e devolve os resultados de PEEK."""

    pilha: list[int] = []
    saidas: list[int | None] = []

    for comando in comandos:
        if comando == "POP":
            if pilha:
                pilha.pop()
        elif comando == "PEEK":
            saidas.append(pilha[-1] if pilha else None)
        else:
            _, valor_str = comando.split(" ", 1)
            pilha.append(int(valor_str))

    return saidas
