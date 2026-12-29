"""Exercício 06 — Min Stack (LeetCode 155)

Enunciado (adaptado do LeetCode 155):
Projete uma classe MinStack que suporte empilhar, desempilhar, consultar o
topo e recuperar o menor elemento da pilha — todas em tempo constante O(1):
  - push(val): coloca o inteiro val no topo da pilha;
  - pop(): remove o elemento do topo da pilha (se vazia, não faz nada);
  - top(): devolve o elemento do topo sem removê-lo (ou None se vazia);
  - get_min(): devolve o menor elemento atualmente na pilha (ou None se vazia).
Valores duplicados do mínimo podem ser empilhados e desempilhados em qualquer
ordem e o mínimo retornado deve permanecer sempre consistente.

Exemplos:
    pilha = MinStack()
    pilha.push(-2)
    pilha.push(0)
    pilha.push(-3)
    pilha.get_min()  -> -3
    pilha.pop()
    pilha.top()      -> 0
    pilha.get_min()  -> -2

Restrições:
    -2**31 <= val <= 2**31 - 1
    Todas as operações push, pop, top e get_min devem rodar em O(1).
    Operações pop, top e get_min em pilha vazia devem ser tratadas com segurança.
    Trate corretamente valores duplicados iguais ao mínimo atual.

Complexidade esperada:
    Tempo: O(1) para push, pop, top e get_min.
    Espaço extra: O(n) — pilha principal e pilha auxiliar de mínimos.
"""

from __future__ import annotations


class MinStack:
    """Pilha LIFO com consulta de mínimo em tempo constante O(1)."""

    def __init__(self) -> None:
        self._valores: list[int] = []
        self._minimos: list[int] = []

    def push(self, val: int) -> None:
        """Empilha val mantendo o mínimo acumulado sincronizado."""

        self._valores.append(val)
        if not self._minimos or val <= self._minimos[-1]:
            self._minimos.append(val)

    def pop(self) -> None:
        """Remove o topo da pilha, atualizando a pilha auxiliar se necessário."""

        if not self._valores:
            return
        removido = self._valores.pop()
        if removido == self._minimos[-1]:
            self._minimos.pop()

    def top(self) -> int | None:
        """Devolve o elemento no topo ou None se a pilha estiver vazia."""

        if not self._valores:
            return None
        return self._valores[-1]

    def get_min(self) -> int | None:
        """Devolve o menor elemento atual ou None se a pilha estiver vazia."""

        if not self._minimos:
            return None
        return self._minimos[-1]
