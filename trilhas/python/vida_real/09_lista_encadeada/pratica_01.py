"""Prática 01 — Cache LRU com OrderedDict

Enunciado:
Serviços web mantêm caches em memória com política LRU (Least Recently
Used): quando o cache atinge a capacidade máxima, o item menos recentemente
acessado ou atualizado é removido em O(1).

Implemente a função executar_cache_lru(capacidade, operacoes) utilizando
collections.OrderedDict para processar uma sequência de operações:
  - ("get", chave): retorna o valor associado (movendo a chave para o fim
    como mais recente) ou None se a chave não existir;
  - ("put", chave, valor): insere ou atualiza a chave, marca-a como mais
    recente e, se ultrapassar capacidade, descarta o item mais antigo com
    popitem(last=False).

Retorne uma lista contendo, em ordem, o resultado de cada operação "get".

Exemplos:
    executar_cache_lru(
        2,
        [("put", "a", 1), ("put", "b", 2), ("get", "a"), ("put", "c", 3), ("get", "b")],
    ) -> [1, None]

    executar_cache_lru(0, [("put", "a", 1), ("get", "a")]) -> [None]

Restrições:
    0 <= capacidade <= 10_000
    0 <= len(operacoes) <= 50_000
    Se capacidade == 0, nenhum item permanece no cache e todo "get" retorna None.
    Modo vida_real: biblioteca padrão liberada (use collections.OrderedDict).

Complexidade esperada:
    Tempo: O(1) por operação -> O(q) para q operações.
    Espaço extra: O(capacidade) para o cache + O(g) para resultados de get.
"""

from __future__ import annotations

from collections import OrderedDict


def _consultar(cache: OrderedDict[str, int], chave: str) -> int | None:
    """Consulta chave no cache LRU atualizando sua recência em O(1)."""

    if chave not in cache:
        return None
    cache.move_to_end(chave)
    return cache[chave]


def _inserir(
    cache: OrderedDict[str, int],
    capacidade: int,
    chave: str,
    valor: int,
) -> None:
    """Insere ou atualiza chave no cache LRU removendo a mais antiga se cheio."""

    if capacidade <= 0:
        return
    if chave in cache:
        cache.move_to_end(chave)
    cache[chave] = valor
    if len(cache) > capacidade:
        cache.popitem(last=False)


def executar_cache_lru(
    capacidade: int,
    operacoes: list[tuple[str, ...]],
) -> list[int | None]:
    """Processa operações get/put sobre um cache LRU e retorna os resultados de get."""

    cache: OrderedDict[str, int] = OrderedDict()
    respostas: list[int | None] = []
    for operacao in operacoes:
        if operacao[0] == "get":
            respostas.append(_consultar(cache, str(operacao[1])))
        elif operacao[0] == "put":
            _inserir(cache, capacidade, str(operacao[1]), int(operacao[2]))
    return respostas
