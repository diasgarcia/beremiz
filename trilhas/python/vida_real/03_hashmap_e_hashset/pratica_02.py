"""Prática 02 — Reconciliação de Pagamentos e Idempotência

Enunciado:
No fechamento diário de pagamentos, o sistema compara as chaves de
idempotência (idempotency-keys) registradas no banco de dados local com as
chaves reportadas pelo gateway de pagamento. Além de reconciliar os dois
conjuntos, é preciso detectar chaves duplicadas dentro de cada origem (sinal
de falha de idempotência).
Implemente a função reconciliar_pagamentos(ids_banco, ids_gateway), que
devolve um dicionário com as cinco chaves exatas (todas com listas ordenadas
em ordem alfabética crescente, sem repetições):
  duplicados_banco: chaves que apareceram 2 ou mais vezes em ids_banco;
  duplicados_gateway: chaves que apareceram 2 ou mais vezes em ids_gateway;
  conciliados: chaves presentes tanto em ids_banco quanto em ids_gateway;
  somente_banco: chaves presentes em ids_banco mas ausentes em ids_gateway;
  somente_gateway: chaves presentes em ids_gateway mas ausentes em ids_banco.
Não modifique as listas recebidas.

Exemplos:
    reconciliar_pagamentos([], []) -> {
        "duplicados_banco": [],
        "duplicados_gateway": [],
        "conciliados": [],
        "somente_banco": [],
        "somente_gateway": [],
    }
    reconciliar_pagamentos(
        ["tx-2", "tx-1", "tx-2", "tx-3"],
        ["tx-3", "tx-4", "tx-4"],
    ) -> {
        "duplicados_banco": ["tx-2"],
        "duplicados_gateway": ["tx-4"],
        "conciliados": ["tx-3"],
        "somente_banco": ["tx-1", "tx-2"],
        "somente_gateway": ["tx-4"],
    }

Restrições:
    0 <= len(ids_banco), len(ids_gateway) <= 100_000
    Não modifique as listas recebidas.
    Use collections.Counter e operações de conjunto (& e -) da biblioteca
    padrão.
    Modo vida_real: a biblioteca padrão está liberada.

Complexidade esperada:
    Tempo: O(n + m + k log k), onde n e m são os tamanhos das entradas e k é
    o número de chaves distintas ordenadas no relatório final.
    Espaço extra: O(n + m) — contadores e conjuntos de chaves.
"""

from __future__ import annotations

from collections import Counter


def reconciliar_pagamentos(
    ids_banco: list[str], ids_gateway: list[str]
) -> dict[str, list[str]]:
    """Detecta duplicidades de idempotência e reconcilia banco vs gateway."""

    contagem_banco = Counter(ids_banco)
    contagem_gateway = Counter(ids_gateway)
    chaves_banco = contagem_banco.keys()
    chaves_gateway = contagem_gateway.keys()

    return {
        "duplicados_banco": sorted(
            chave for chave, qtd in contagem_banco.items() if qtd > 1
        ),
        "duplicados_gateway": sorted(
            chave for chave, qtd in contagem_gateway.items() if qtd > 1
        ),
        "conciliados": sorted(chaves_banco & chaves_gateway),
        "somente_banco": sorted(chaves_banco - chaves_gateway),
        "somente_gateway": sorted(chaves_gateway - chaves_banco),
    }
