"""Prática 02 — Catálogo de SKUs de Variantes de Produto

Enunciado:
Um e-commerce cadastra produtos a partir de um prefixo e uma lista de grupos
de atributos (por exemplo: cor, tamanho e voltagem). Cada variante precisa
receber um código SKU único combinando o prefixo e um valor de cada grupo,
todos sem espaços nas bordas, em maiúsculas e separados por "-".

Implemente a função gerar_skus_variantes(prefixo, atributos) utilizando
itertools.product para combinar os grupos de atributos na ordem recebida:
  - se atributos for vazio e prefixo (sem espaços) não for vazio, retorne
    [prefixo_normalizado];
  - se algum grupo dentro de atributos for vazio (ex.: [["azul"], []]),
    nenhuma variante completa existe e o retorno deve ser [];
  - se prefixo for vazio/espaços e atributos tiver grupos válidos, monte o
    SKU apenas com os atributos separados por "-".

Exemplos:
    gerar_skus_variantes("cam", [["azul", "preto"], ["p", "m"]])
        -> ["CAM-AZUL-P", "CAM-AZUL-M", "CAM-PRETO-P", "CAM-PRETO-M"]
    gerar_skus_variantes("caf", [["110v", "220v"]])
        -> ["CAF-110V", "CAF-220V"]
    gerar_skus_variantes("item", [])
        -> ["ITEM"]
    gerar_skus_variantes("cam", [["azul"], []])
        -> []

Restrições:
    0 <= len(atributos) <= 6
    Produto total de variantes <= 20_000.
    Não modifique a lista atributos recebida.
    Modo vida_real: biblioteca padrão liberada (use itertools.product).

Complexidade esperada:
    Tempo: O(k * P), onde k = len(atributos) e P = produto dos tamanhos.
    Espaço extra: O(k * P) para armazenar a lista final de SKUs.
"""

from __future__ import annotations

from itertools import product


def gerar_skus_variantes(prefixo: str, atributos: list[list[str]]) -> list[str]:
    """Gera todos os códigos SKU combinando prefixo e atributos com product."""

    base = prefixo.strip().upper()
    if not atributos:
        return [base] if base else []

    grupos = [[item.strip().upper() for item in grupo] for grupo in atributos]
    inicio = (base,) if base else ()
    return ["-".join((*inicio, *combinacao)) for combinacao in product(*grupos)]
