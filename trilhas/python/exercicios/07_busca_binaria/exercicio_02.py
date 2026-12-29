"""Exercício 02 — Raiz Inteira pelo Meio do Caminho

Enunciado:
Dado um inteiro não negativo x, implemente a função raiz_inteira(x), que
devolve a parte inteira da raiz quadrada de x (isto é, o maior inteiro r >= 0
tal que r * r <= x). Calcule o resultado usando busca binária no intervalo
[0, x], sem utilizar math.sqrt, math.isqrt nem exponenciação fracionária
(como x ** 0.5).

Exemplos:
    raiz_inteira(0)   -> 0
    raiz_inteira(1)   -> 1
    raiz_inteira(2)   -> 1
    raiz_inteira(4)   -> 2
    raiz_inteira(8)   -> 2
    raiz_inteira(9)   -> 3
    raiz_inteira(15)  -> 3

Restrições:
    0 <= x <= 10**18
    Não use math.sqrt, math.isqrt nem potência fracionária.
    Use busca binária com cálculo seguro do meio para rodar em O(log x).
    Funcione com precisão exata mesmo para valores grandes (como 10**18).

Complexidade esperada:
    Tempo: O(log x) — no máximo cerca de 60 iterações até 10**18.
    Espaço extra: O(1) — apenas variáveis escalares.
"""

from __future__ import annotations


def raiz_inteira(x: int) -> int:
    """Devolve o maior inteiro r >= 0 tal que r * r <= x via busca binária."""

    if x < 2:
        return x

    esq = 1
    direita = x // 2
    resposta = 1

    while esq <= direita:
        meio = esq + (direita - esq) // 2
        quadrado = meio * meio
        if quadrado == x:
            return meio
        if quadrado < x:
            resposta = meio
            esq = meio + 1
        else:
            direita = meio - 1

    return resposta
