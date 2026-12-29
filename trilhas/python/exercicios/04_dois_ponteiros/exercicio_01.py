"""Exercício 01 — O Espelho da Estrada

Enunciado:
Dois viajantes partem das pontas opostas de uma estrada numerada e caminham um
em direção ao outro comparando os marcos que encontram. Implemente a função
eh_lista_espelhada(valores), que devolve True se a lista de inteiros for igual
quando lida da esquerda para a direita e da direita para a esquerda, e False
caso contrário. Utilize dois ponteiros convergentes (esq e dir) sem criar
cópia invertida da lista e sem modificar a entrada.

Exemplos:
    eh_lista_espelhada([])                 -> True
    eh_lista_espelhada([7])                -> True
    eh_lista_espelhada([4, 4])             -> True
    eh_lista_espelhada([4, 5])             -> False
    eh_lista_espelhada([1, 2, 3, 2, 1])    -> True
    eh_lista_espelhada([1, 2, 2, 1])       -> True
    eh_lista_espelhada([-3, 0, -3])        -> True
    eh_lista_espelhada([1, 2, 3, 4, 1])    -> False

Restrições:
    0 <= len(valores) <= 200_000
    -10**9 <= valores[i] <= 10**9
    Não modifique a lista recebida.
    Não construa uma lista invertida para comparar; use dois ponteiros em O(1)
    de espaço extra.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada posição é visitada no máximo uma vez.
    Espaço extra: O(1) — apenas os dois índices convergentes.
"""

from __future__ import annotations


def eh_lista_espelhada(valores: list[int]) -> bool:
    """Verifica se a lista é palíndroma usando dois ponteiros convergentes."""

    esq = 0
    dir = len(valores) - 1
    while esq < dir:
        if valores[esq] != valores[dir]:
            return False
        esq += 1
        dir -= 1
    return True
