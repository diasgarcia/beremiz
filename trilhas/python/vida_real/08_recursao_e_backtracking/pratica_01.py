"""Prática 01 — Achatamento de Payload JSON Aninhado

Enunciado:
Sistemas de observabilidade e indexação frequentemente precisam transformar
estruturas JSON arbitrariamente aninhadas (dicionários e listas) em um
dicionário plano de chaves hierárquicas separadas por um delimitador.

Implemente a função achatar_json_aninhado(payload, separador=".") que
percorre recursivamente dicionários e listas aninhados e devolve um novo
dicionário plano:
  - chaves de dicionários são concatenadas com o separador;
  - elementos de listas usam seu índice decimal ("0", "1", ...) como chave;
  - dicionário ou lista vazios na raiz retornam {};
  - dicionário ou lista vazios dentro de uma chave preservam a chave com
    valor {} ou [], respectivamente;
  - valores escalares (int, float, str, bool, None) são folhas.

Exemplos:
    achatar_json_aninhado({}) -> {}
    achatar_json_aninhado({"a": 1, "b": {"c": 2}}) -> {"a": 1, "b.c": 2}
    achatar_json_aninhado({"tags": ["py", "algo"]}) -> {"tags.0": "py", "tags.1": "algo"}
    achatar_json_aninhado({"meta": {}}, separador="/") -> {"meta": {}}

Restrições:
    Profundidade de aninhamento <= 100.
    Não modifique o payload original.
    Modo vida_real: biblioteca padrão liberada (isinstance, enumerate, etc.).

Complexidade esperada:
    Tempo: O(n), onde n é o número total de nós e folhas do payload.
    Espaço extra: O(n) para o dicionário achatado + O(profundidade) na pilha.
"""

from __future__ import annotations

from typing import Any


def _juntar_chave(prefixo: str, segmento: str, separador: str) -> str:
    """Combina o prefixo atual com o próximo segmento de caminho."""

    return f"{prefixo}{separador}{segmento}" if prefixo else segmento


def _percorrer(
    valor: Any,
    prefixo: str,
    destino: dict[str, Any],
    separador: str,
) -> None:
    """Percorre recursivamente dicionários e listas preenchendo destino."""

    if isinstance(valor, dict):
        pares = valor.items()
        vazio: Any = {}
    elif isinstance(valor, list):
        pares = enumerate(valor)
        vazio = []
    else:
        destino[prefixo] = valor
        return

    if not valor:
        if prefixo:
            destino[prefixo] = vazio
        return

    for segmento, item in pares:
        proxima_chave = _juntar_chave(prefixo, str(segmento), separador)
        _percorrer(item, proxima_chave, destino, separador)


def achatar_json_aninhado(payload: Any, separador: str = ".") -> dict[str, Any]:
    """Retorna um dicionário plano representando todos os caminhos do payload."""

    destino: dict[str, Any] = {}
    _percorrer(payload, "", destino, separador)
    return destino
