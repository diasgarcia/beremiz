"""Exercício 05 — Evaluate Reverse Polish Notation (LeetCode 150)

Enunciado (adaptado do LeetCode 150):
Você recebe uma lista de strings tokens que representa uma expressão aritmética
em Notação Polonesa Reversa (RPN). Os operadores válidos são "+", "-", "*" e
"/". Cada operando é um inteiro (positivo, zero ou negativo) ou o resultado de
uma subexpressão anterior. A divisão entre dois inteiros deve sempre truncar em
direção a zero (por exemplo, 6 / -132 = 0 e -7 / 2 = -3). Implemente a função
eval_rpn(tokens), que devolve o valor inteiro resultante da expressão. Para
uma lista vazia de tokens, devolva 0. Trate a lista de entrada como somente
leitura.

Exemplos:
    eval_rpn([])                                              -> 0
    eval_rpn(["42"])                                          -> 42
    eval_rpn(["2", "1", "+", "3", "*"])                       -> 9
    eval_rpn(["4", "13", "5", "/", "+"])                      -> 6
    eval_rpn(["10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"]) -> 22
    eval_rpn(["-7", "2", "/"])                                -> -3

Restrições:
    0 <= len(tokens) <= 100_000
    Quando não vazia, a expressão RPN é sempre válida e nunca divide por zero.
    Não modifique a lista tokens recebida.
    Na subtração e na divisão, preserve a ordem: o primeiro pop é o operando
    direito e o segundo pop é o operando esquerdo.

Complexidade esperada:
    Tempo: O(n) — cada token é processado uma vez.
    Espaço extra: O(n) — pilha de operandos intermediários.
"""

from __future__ import annotations


def _aplicar_operador(operador: str, esquerda: int, direita: int) -> int:
    if operador == "+":
        return esquerda + direita
    if operador == "-":
        return esquerda - direita
    if operador == "*":
        return esquerda * direita
    return int(esquerda / direita)


def eval_rpn(tokens: list[str]) -> int:
    """Avalia uma expressão em Notação Polonesa Reversa (RPN)."""

    if not tokens:
        return 0

    operadores = {"+", "-", "*", "/"}
    pilha: list[int] = []

    for token in tokens:
        if token in operadores:
            direita = pilha.pop()
            esquerda = pilha.pop()
            pilha.append(_aplicar_operador(token, esquerda, direita))
        else:
            pilha.append(int(token))

    return pilha[-1]
