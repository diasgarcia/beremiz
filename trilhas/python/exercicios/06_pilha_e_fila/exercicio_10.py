"""Exercício 10 — A Fila das Duas Pilhas

Enunciado:
Construa uma classe FilaComPilhas que simule uma fila FIFO (primeiro a entrar
é o primeiro a sair) usando exclusivamente duas pilhas (listas Python usando
apenas operações de pilha no topo: append, pop e acesso ao índice -1).
Implemente os métodos:
  - enfileirar(valor): insere o inteiro valor no final da fila;
  - desenfileirar(): remove e devolve o elemento da frente da fila (ou None se
    a fila estiver vazia);
  - frente(): devolve o elemento da frente sem removê-lo (ou None se vazia);
  - vazia(): devolve True se a fila não tiver elementos e False caso contrário.
A transferência entre as duas pilhas deve acontecer apenas sob demanda quando
a pilha de saída estiver vazia, garantindo custo amortizado O(1) por operação.

Exemplos:
    fila = FilaComPilhas()
    fila.vazia()          -> True
    fila.enfileirar(10)
    fila.enfileirar(20)
    fila.frente()         -> 10
    fila.desenfileirar()  -> 10
    fila.frente()         -> 20
    fila.desenfileirar()  -> 20
    fila.desenfileirar()  -> None

Restrições:
    -10**9 <= valor <= 10**9
    Use apenas duas listas manipuladas como pilhas (sem pop(0), sem deque).
    Garanta custo amortizado O(1) para enfileirar, desenfileirar e frente.
    Trate operações em fila vazia devolvendo None em desenfileirar e frente.

Complexidade esperada:
    Tempo: O(1) amortizado por operação.
    Espaço extra: O(n) — elementos distribuídos entre as duas pilhas.
"""

from __future__ import annotations


class FilaComPilhas:
    """Fila FIFO implementada com duas pilhas e custo amortizado O(1)."""

    def __init__(self) -> None:
        self._entrada: list[int] = []
        self._saida: list[int] = []

    def _transferir_se_necessario(self) -> None:
        if not self._saida:
            while self._entrada:
                self._saida.append(self._entrada.pop())

    def enfileirar(self, valor: int) -> None:
        """Insere valor no final da fila."""

        self._entrada.append(valor)

    def desenfileirar(self) -> int | None:
        """Remove e devolve o elemento da frente, ou None se vazia."""

        self._transferir_se_necessario()
        if not self._saida:
            return None
        return self._saida.pop()

    def frente(self) -> int | None:
        """Consulta o elemento da frente sem remover, ou None se vazia."""

        self._transferir_se_necessario()
        if not self._saida:
            return None
        return self._saida[-1]

    def vazia(self) -> bool:
        """Devolve True se não há elementos na fila."""

        return not self._entrada and not self._saida
