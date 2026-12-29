"""Prática 01 — Faturamento por Categoria e Status

Enunciado:
O painel de vendas de um e-commerce recebe uma lista de pedidos no formato
(categoria, status, valor_centavos) e precisa consolidar o faturamento
agrupado primeiro por categoria e, dentro de cada categoria, por status
(somando os valores em centavos).
Implemente a função agrupar_faturamento(pedidos), que devolve um dicionário
comum dict[str, dict[str, int]] mapeando cada categoria para um dicionário
de status -> soma_centavos.
Regras:
  - lista vazia devolve {};
  - normalize categoria e status removendo espaços nas bordas e convertendo
    para minúsculas (.strip().lower());
  - ignore pedidos com categoria ou status vazios após a normalização;
  - devolva dicionários comuns (dict, nunca defaultdict) sem modificar a
    lista recebida.

Exemplos:
    agrupar_faturamento([]) -> {}
    agrupar_faturamento([
        ("Livros", "pago", 5000),
        ("livros", "PAGO", 3000),
        ("Livros", "pendente", 2000),
        ("Jogos", "pago", 12000),
    ]) -> {
        "livros": {"pago": 8000, "pendente": 2000},
        "jogos": {"pago": 12000},
    }

Restrições:
    0 <= len(pedidos) <= 100_000
    Não modifique a lista recebida.
    Use collections.defaultdict para agrupar e converta para dict comum no
    retorno.
    Modo vida_real: a biblioteca padrão está liberada.

Complexidade esperada:
    Tempo: O(n) médio — uma passagem acumulando por (categoria, status).
    Espaço extra: O(c * s), onde c é o número de categorias e s o de status.
"""

from __future__ import annotations

from collections import defaultdict


def agrupar_faturamento(
    pedidos: list[tuple[str, str, int]],
) -> dict[str, dict[str, int]]:
    """Agrupa e soma faturamento em centavos por categoria e status."""

    acumulado: defaultdict[str, defaultdict[str, int]] = defaultdict(
        lambda: defaultdict(int)
    )
    for categoria_raw, status_raw, valor in pedidos:
        categoria: str = categoria_raw.strip().lower()
        status: str = status_raw.strip().lower()
        if not categoria or not status:
            continue
        acumulado[categoria][status] += valor
    return {categoria: dict(totais) for categoria, totais in acumulado.items()}
