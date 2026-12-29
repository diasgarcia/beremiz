"""Exercício 07 — O Par de Pesos Exatos

Enunciado:
O mercador precisa saber se existem dois fardos distintos (em índices
diferentes i != j) cuja soma dos pesos seja exatamente igual a um alvo.
Implemente a função existe_par_com_soma(valores, alvo), que devolve True se
existir pelo menos um par de índices distintos com valores[i] + valores[j]
== alvo, e False caso contrário.
Regras:
  - um mesmo elemento não pode ser usado duas vezes (ex.: em [3, 1, 4] com
    alvo 6, o 3 único não forma par consigo mesmo -> False);
  - dois elementos iguais em posições distintas podem se combinar
    (ex.: em [3, 3] com alvo 6 -> True);
  - lista vazia ou com um único elemento devolve False;
  - não modifique a lista recebida.
Resolva em uma única passagem usando um set de valores já vistos, consultando
o complemento (alvo - valor) ANTES de inserir o valor atual no conjunto.

Exemplos:
    existe_par_com_soma([], 0)          -> False
    existe_par_com_soma([3], 6)         -> False
    existe_par_com_soma([3, 1, 4], 6)   -> False
    existe_par_com_soma([3, 3], 6)      -> True
    existe_par_com_soma([2, 7, 11], 9)  -> True
    existe_par_com_soma([-4, 1, 4], 0)  -> True

Restrições:
    0 <= len(valores) <= 100_000
    -10**9 <= valores[i], alvo <= 10**9
    Não modifique a lista recebida.
    Modo fundamentos: use set em passagem única com proteção contra mesmo
    índice; proibido sorted(), .sort() e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) médio — uma única passada pela lista.
    Espaço extra: O(n) — conjunto de valores já visitados.
"""

from __future__ import annotations


def existe_par_com_soma(valores: list[int], alvo: int) -> bool:
    """Devolve True se existirem dois índices distintos cuja soma seja alvo."""

    vistos: set[int] = set()
    for valor in valores:
        if (alvo - valor) in vistos:
            return True
        vistos.add(valor)
    return False
