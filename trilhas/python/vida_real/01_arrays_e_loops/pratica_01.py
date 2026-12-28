"""Prática 01 — Fechamento Financeiro do Mês

Enunciado:
O time de finanças da empresa recebeu a lista de lançamentos do mês: valores
positivos são receitas, valores negativos são despesas e zeros são ignorados
nas somas. Implemente a função resumo_financeiro(lancamentos), que devolve um
dicionário com as chaves exatas:
  receitas: soma dos lançamentos positivos;
  despesas: soma do valor absoluto dos lançamentos negativos;
  saldo: receitas - despesas;
  maior_lancamento: o maior valor da lista (com sinal), ou 0 se a lista for vazia;
  quantidade: quantidade total de lançamentos (incluindo zeros).
Trate a lista recebida como somente leitura (não modifique a entrada). Para
lista vazia, devolva todas as métricas zeradas.

Exemplos:
    resumo_financeiro([])
        -> {"receitas": 0, "despesas": 0, "saldo": 0, "maior_lancamento": 0, "quantidade": 0}
    resumo_financeiro([42])
        -> {"receitas": 42, "despesas": 0, "saldo": 42, "maior_lancamento": 42, "quantidade": 1}
    resumo_financeiro([100, -20, 50, -30])
        -> {"receitas": 150, "despesas": 50, "saldo": 100, "maior_lancamento": 100, "quantidade": 4}
    resumo_financeiro([-10, -20, -30])
        -> {"receitas": 0, "despesas": 60, "saldo": -60, "maior_lancamento": -10, "quantidade": 3}
    resumo_financeiro([0, 0, 0])
        -> {"receitas": 0, "despesas": 0, "saldo": 0, "maior_lancamento": 0, "quantidade": 3}

Restrições:
    0 <= len(lancamentos) <= 200_000
    -10**9 <= lancamentos[i] <= 10**9
    Não modifique a lista recebida.
    Devolva um dicionário com as chaves exatas: receitas, despesas, saldo,
    maior_lancamento e quantidade.
    maior_lancamento é o maior valor com sinal (pode ser negativo); 0 se vazio.
    Zeros contam apenas em quantidade.
    Modo vida_real: a biblioteca padrão está liberada. Prefira as ferramentas
    idiomáticas da linguagem (sum, max, len, comprehensions, generator
    expressions, map, filter) em vez de reescrever laços manuais.

Complexidade esperada:
    Tempo: O(n) — somas e máximo em passadas lineares.
    Espaço extra: O(1) — acumuladores (generators não alocam listas).
"""

from __future__ import annotations


def resumo_financeiro(lancamentos: list[int]) -> dict[str, int]:
    """Devolve as métricas financeiras do mês a partir dos lançamentos."""

    receitas = sum(valor for valor in lancamentos if valor > 0)
    despesas = sum(abs(valor) for valor in lancamentos if valor < 0)
    return {
        "receitas": receitas,
        "despesas": despesas,
        "saldo": receitas - despesas,
        "maior_lancamento": max(lancamentos, default=0),
        "quantidade": len(lancamentos),
    }
