"""Prática 01 — Histórico de Undo e Redo de Editor

Enunciado:
Você está implementando o controle de histórico de um editor de texto simples
usando duas pilhas: uma de estados anteriores (undo) e outra de estados
desfeitos (redo). Implemente a classe EditorHistorico com os métodos:
  - escrever(trecho): anexa a string trecho ao documento atual, registra o
    estado anterior no histórico de undo e limpa a pilha de redo;
  - desfazer(): restaura o estado imediatamente anterior e move o estado atual
    para a pilha de redo (se não houver o que desfazer, não altera nada);
  - refazer(): reaplica o último estado desfeito e guarda o estado atual na
    pilha de undo (se a pilha de redo estiver vazia, não altera nada);
  - texto_atual(): devolve o texto atual do documento.
O documento começa vazio ("").

Exemplos:
    ed = EditorHistorico()
    ed.escrever("ola")
    ed.escrever(" mundo")
    ed.texto_atual()  -> "ola mundo"
    ed.desfazer()
    ed.texto_atual()  -> "ola"
    ed.refazer()
    ed.texto_atual()  -> "ola mundo"
    ed.desfazer()
    ed.escrever("!")
    ed.refazer()
    ed.texto_atual()  -> "ola!"

Restrições:
    Os trechos podem ser strings curtas ou vazias.
    Uma nova chamada a escrever() invalida todo o histórico de redo.
    Chamar desfazer() ou refazer() com histórico vazio deve ser seguro.
    Modo vida_real: use as estruturas idiomáticas da biblioteca padrão
    (collections.deque ou list como pilha).

Complexidade esperada:
    Tempo: O(1) para desfazer/refazer e O(k) para montar o novo estado em escrever.
    Espaço extra: O(h) proporcional aos estados armazenados no histórico.
"""

from __future__ import annotations

from collections import deque


class EditorHistorico:
    """Editor simples com histórico de undo e redo baseado em duas pilhas."""

    def __init__(self) -> None:
        self._atual: str = ""
        self._undo: deque[str] = deque()
        self._redo: deque[str] = deque()

    def escrever(self, trecho: str) -> None:
        """Anexa trecho ao documento e limpa o ramo de redo."""

        self._undo.append(self._atual)
        self._atual = f"{self._atual}{trecho}"
        self._redo.clear()

    def desfazer(self) -> None:
        """Restaura o estado anterior, se existir."""

        if not self._undo:
            return
        self._redo.append(self._atual)
        self._atual = self._undo.pop()

    def refazer(self) -> None:
        """Reaplica o último estado desfeito, se existir."""

        if not self._redo:
            return
        self._undo.append(self._atual)
        self._atual = self._redo.pop()

    def texto_atual(self) -> str:
        """Devolve o conteúdo atual do documento."""

        return self._atual
