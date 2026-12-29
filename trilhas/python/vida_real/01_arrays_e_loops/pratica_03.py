"""Prática 03 — Fechamento do Carrinho de Compras

Enunciado:
O checkout de um e-commerce recebe as linhas de um carrinho de compras. Cada
linha é uma tupla (nome, quantidade, preco_unitario), com o preço unitário em
centavos. Implemente a função fechar_carrinho(itens), que devolve um
dicionário com as chaves exatas:
  subtotal: soma de quantidade * preco_unitario de todas as linhas;
  desconto: 10% do subtotal em divisão inteira (subtotal // 10) quando o
    subtotal for maior ou igual a 100_000 centavos (R$ 1.000,00); caso
    contrário, 0;
  total: subtotal - desconto;
  quantidade_total: soma das quantidades de todas as linhas;
  linhas: quantidade de linhas do carrinho;
  produto_mais_caro: nome do item com maior preco_unitario (em caso de
    empate, o que aparece primeiro na lista; string vazia se o carrinho
    estiver vazio).
Trate a lista recebida como somente leitura (não modifique a entrada). Para
carrinho vazio, devolva todas as métricas zeradas e produto_mais_caro "".

Exemplos:
    fechar_carrinho([])
        -> {"subtotal": 0, "desconto": 0, "total": 0, "quantidade_total": 0, "linhas": 0, "produto_mais_caro": ""}
    fechar_carrinho([("teclado", 1, 30000), ("mouse", 2, 5000), ("cabo", 3, 2500)])
        -> {"subtotal": 47500, "desconto": 0, "total": 47500, "quantidade_total": 6, "linhas": 3, "produto_mais_caro": "teclado"}
    fechar_carrinho([("monitor", 2, 80000), ("mouse", 5, 4000)])
        -> {"subtotal": 180000, "desconto": 18000, "total": 162000, "quantidade_total": 7, "linhas": 2, "produto_mais_caro": "monitor"}
    fechar_carrinho([("notebook", 1, 100000)])
        -> {"subtotal": 100000, "desconto": 10000, "total": 90000, "quantidade_total": 1, "linhas": 1, "produto_mais_caro": "notebook"}
    fechar_carrinho([("alpha", 1, 5000), ("beta", 2, 5000)])
        -> {"subtotal": 15000, "desconto": 0, "total": 15000, "quantidade_total": 3, "linhas": 2, "produto_mais_caro": "alpha"}

Restrições:
    0 <= len(itens) <= 200_000
    Cada item é uma tupla (nome, quantidade, preco_unitario) com nome não
    vazio, 1 <= quantidade <= 1_000 e 0 <= preco_unitario <= 1_000_000
    (valores em centavos).
    Não modifique a lista recebida.
    Devolva um dicionário com as chaves exatas: subtotal, desconto, total,
    quantidade_total, linhas e produto_mais_caro.
    desconto = subtotal // 10 se subtotal >= 100_000; caso contrário 0.
    produto_mais_caro usa como critério o preco_unitario; em empate, vence o
    primeiro item da lista; para carrinho vazio, devolva "".
    Modo vida_real: a biblioteca padrão está liberada. Prefira as ferramentas
    idiomáticas da linguagem (sum, max com key/default, len, generator
    expressions, comprehensions, map, filter, reduce) em vez de reescrever
    laços manuais.

Complexidade esperada:
    Tempo: O(n) — somas, contagem e máximo em passadas lineares.
    Espaço extra: O(1) — acumuladores/generators sem listas intermediárias.
"""

from __future__ import annotations


def fechar_carrinho(itens: list[tuple[str, int, int]]) -> dict[str, int | str]:
    """Consolida o carrinho e devolve subtotal, desconto, total e métricas."""

    subtotal = sum(quantidade * preco for _, quantidade, preco in itens)
    desconto = subtotal // 10 if subtotal >= 100_000 else 0
    quantidade_total = sum(quantidade for _, quantidade, _ in itens)
    mais_caro = max(itens, key=lambda item: item[2], default=("", 0, 0))
    return {
        "subtotal": subtotal,
        "desconto": desconto,
        "total": subtotal - desconto,
        "quantidade_total": quantidade_total,
        "linhas": len(itens),
        "produto_mais_caro": mais_caro[0],
    }
