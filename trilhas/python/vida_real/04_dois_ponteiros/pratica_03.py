"""Prática 03 — Emparelhamento de Ofertas no Order Book

Enunciado:
Um motor simplificado de order book recebe duas listas de preços inteiros já
ordenadas em ordem não-decrescente: compras (ofertas do livro A) e vendas
(ofertas do livro B), além de um inteiro orcamento. Implemente a função
emparelhar_ofertas_orcamento(compras, vendas, orcamento), que devolve a tupla
(preco_compra, preco_venda) com a MAIOR soma possível que seja menor ou igual
a orcamento. Em caso de empate na soma máxima, devolva o par com menor
preco_compra. Se nenhuma combinação couber no orçamento (ou alguma lista
estiver vazia), devolva None. Não modifique as listas recebidas.

Exemplos:
    emparelhar_ofertas_orcamento([], [10, 20], 30)              -> None
    emparelhar_ofertas_orcamento([10, 20, 30], [5, 15, 25], 40) -> (10, 25)
    emparelhar_ofertas_orcamento([10, 20, 30], [5, 15, 25], 45) -> (20, 25)
    emparelhar_ofertas_orcamento([50, 60], [50, 60], 80)        -> None

Restrições:
    0 <= len(compras), len(vendas) <= 100_000
    compras e vendas já estão ordenadas em ordem não-decrescente.
    -10**9 <= preco, orcamento <= 10**9
    Não modifique compras nem vendas.
    Em caso de empate na soma máxima <= orcamento, prefira o menor preco_compra.
    Modo vida_real: a biblioteca padrão está liberada. Use bisect.bisect_right
    para localizar o maior complemento viável em vendas sem busca linear.

Complexidade esperada:
    Tempo: O(n log m) — para cada oferta de compra, busca binária em vendas.
    Espaço extra: O(1) — apenas variáveis de melhor par.
"""

from __future__ import annotations

from bisect import bisect_right


def emparelhar_ofertas_orcamento(
    compras: list[int],
    vendas: list[int],
    orcamento: int,
) -> tuple[int, int] | None:
    """Encontra o par (compra, venda) de maior soma <= orcamento via bisect_right."""

    if not vendas:
        return None
    melhor: tuple[int, int] | None = None
    melhor_soma = 0
    for compra in compras:
        idx = bisect_right(vendas, orcamento - compra) - 1
        if idx >= 0:
            venda = vendas[idx]
            soma = compra + venda
            if melhor is None or soma > melhor_soma:
                melhor = (compra, venda)
                melhor_soma = soma
    return melhor
