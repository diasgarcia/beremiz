"""Exercício 04 — O Inventário de Símbolos

Enunciado:
O inventário da biblioteca reúne termos de vários idiomas (incluindo acentos,
palavras inteiras e símbolos variados), então um array fixo de 26 letras não
basta mais. Implemente a função contar_frequencias(itens), que recebe uma
lista de strings e devolve um dicionário mapeando cada string distinta para a
quantidade de vezes que ela aparece na lista.
Regras:
  - lista vazia devolve {};
  - a comparação é exata e sensível a caixa ("Sol" e "sol" são chaves
    diferentes);
  - strings vazias "" também são itens válidos e devem ser contadas;
  - não modifique a lista recebida.
Monte o dicionário manualmente com dict e .get(item, 0) + 1, sem usar
collections.Counter.

Exemplos:
    contar_frequencias([])                          -> {}
    contar_frequencias(["sol"])                     -> {"sol": 1}
    contar_frequencias(["sol", "lua", "sol"])       -> {"sol": 2, "lua": 1}
    contar_frequencias(["Sol", "sol"])              -> {"Sol": 1, "sol": 1}
    contar_frequencias(["café", "café", "chá"])     -> {"café": 2, "chá": 1}

Restrições:
    0 <= len(itens) <= 100_000
    Não modifique a lista recebida.
    Modo fundamentos: use dict nativo com atualização manual; proibido
    collections.Counter, collections.defaultdict, sorted(), .sort() e
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) médio — uma inserção/atualização por item.
    Espaço extra: O(k), onde k é a quantidade de strings distintas.
"""

from __future__ import annotations


def contar_frequencias(itens: list[str]) -> dict[str, int]:
    """Devolve um dicionário com a contagem de cada string em itens."""

    frequencias: dict[str, int] = {}
    for item in itens:
        frequencias[item] = frequencias.get(item, 0) + 1
    return frequencias
