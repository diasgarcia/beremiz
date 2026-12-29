"""Prática 02 — Compactação e Deduplicação de ETL Ordenado

Enunciado:
Um estágio de ETL recebe registros já ordenados por chave de métrica no
formato (chave, valor) — por exemplo, a saída de um ORDER BY no banco ou de
um merge de partições. Implemente a função compactar_registros_etl(registros),
que agrupa registros consecutivos com a mesma chave e devolve uma nova lista
de tuplas (chave, soma_dos_valores) na mesma ordem das chaves, sem duplicatas
e sem usar dicionário de contagem global. Não modifique a lista recebida.

Exemplos:
    compactar_registros_etl([]) -> []
    compactar_registros_etl([("cpu", 10)]) -> [("cpu", 10)]
    compactar_registros_etl([("cpu", 10), ("cpu", 15), ("mem", 40)])
        -> [("cpu", 25), ("mem", 40)]
    compactar_registros_etl([("a", 5), ("a", -5), ("b", 0)])
        -> [("a", 0), ("b", 0)]

Restrições:
    0 <= len(registros) <= 200_000
    registros já está ordenado pela chave (primeiro elemento da tupla).
    -10**9 <= valor <= 10**9
    Não modifique a lista recebida.
    Modo vida_real: a biblioteca padrão está liberada. Prefira itertools.groupby
    combinado com sum() em generator expression para baixo consumo de memória.

Complexidade esperada:
    Tempo: O(n) — uma passada agrupando chaves adjacentes.
    Espaço extra: O(k) — apenas a lista compactada de k chaves únicas.
"""

from __future__ import annotations

from itertools import groupby


def compactar_registros_etl(
    registros: list[tuple[str, int]],
) -> list[tuple[str, int]]:
    """Consolida registros ordenados por chave somando valores via itertools.groupby."""

    return [
        (chave, sum(valor for _, valor in grupo))
        for chave, grupo in groupby(registros, key=lambda item: item[0])
    ]
