"""Exercício 01 — O Catálogo de Selos

Enunciado:
O guardião do arquivo mantém uma lista de selos autorizados e recebe uma
remessa de códigos solicitados para consulta. Implemente a função
contar_autorizados(solicitados, autorizados), que devolve quantos itens da
lista solicitados pertencem ao catálogo de autorizados.
Regras:
  - se um código autorizado aparecer mais de uma vez em solicitados, cada
    ocorrência em solicitados conta normalmente;
  - duplicados dentro de autorizados não multiplicam a contagem;
  - se qualquer uma das listas estiver vazia, devolva 0;
  - não modifique nenhuma das listas recebidas.
Converta autorizados em um set antes do laço para responder cada consulta em
tempo O(1) médio, evitando busca linear O(n * m).

Exemplos:
    contar_autorizados([], [1, 2, 3])               -> 0
    contar_autorizados([1, 2, 3], [])               -> 0
    contar_autorizados([10, 20, 10, 30], [10, 40])  -> 2
    contar_autorizados([-5, 0, 5], [0, -5, -5])     -> 2
    contar_autorizados([7, 8, 9], [1, 2, 3])        -> 0

Restrições:
    0 <= len(solicitados) <= 100_000
    0 <= len(autorizados) <= 100_000
    -10**9 <= valores <= 10**9
    Não modifique as listas recebidas.
    Modo fundamentos: use set para pertinência em O(1); proibido sorted(),
    .sort() e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n + m), onde n = len(solicitados) e m = len(autorizados).
    Espaço extra: O(m) — conjunto de códigos autorizados.
"""

from __future__ import annotations


def contar_autorizados(solicitados: list[int], autorizados: list[int]) -> int:
    """Conta quantos elementos de solicitados existem em autorizados."""

    if not solicitados or not autorizados:
        return 0
    catalogo: set[int] = set(autorizados)
    total: int = 0
    for codigo in solicitados:
        if codigo in catalogo:
            total += 1
    return total
