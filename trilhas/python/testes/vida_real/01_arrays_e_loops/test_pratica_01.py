"""Testes da Prática 01 — Fechamento Financeiro do Mês."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/01_arrays_e_loops/pratica_01.py")
resumo_financeiro = sol.resumo_financeiro

iniciar(
    arquivo_fonte="vida_real/01_arrays_e_loops/pratica_01.py",
    limite_ccn=8,
    metodos=["resumo_financeiro"],
    modo="vida_real",
)

resultado(
    "lista vazia",
    {"receitas": 0, "despesas": 0, "saldo": 0, "maior_lancamento": 0, "quantidade": 0},
    resumo_financeiro([]),
)
resultado(
    "um lancamento positivo",
    {"receitas": 42, "despesas": 0, "saldo": 42, "maior_lancamento": 42, "quantidade": 1},
    resumo_financeiro([42]),
)
resultado(
    "um lancamento negativo",
    {"receitas": 0, "despesas": 42, "saldo": -42, "maior_lancamento": -42, "quantidade": 1},
    resumo_financeiro([-42]),
)
resultado(
    "um lancamento zero",
    {"receitas": 0, "despesas": 0, "saldo": 0, "maior_lancamento": 0, "quantidade": 1},
    resumo_financeiro([0]),
)

original = [100, -20, 50, -30]
saida = resumo_financeiro(original)
resultado(
    "exemplo misto",
    {"receitas": 150, "despesas": 50, "saldo": 100, "maior_lancamento": 100, "quantidade": 4},
    saida,
)
resultado("lancamentos preservados", [100, -20, 50, -30], original)
resultado(
    "apenas receitas",
    {"receitas": 60, "despesas": 0, "saldo": 60, "maior_lancamento": 30, "quantidade": 3},
    resumo_financeiro([10, 20, 30]),
)
resultado(
    "apenas despesas",
    {"receitas": 0, "despesas": 60, "saldo": -60, "maior_lancamento": -10, "quantidade": 3},
    resumo_financeiro([-10, -20, -30]),
)
resultado(
    "todos zeros",
    {"receitas": 0, "despesas": 0, "saldo": 0, "maior_lancamento": 0, "quantidade": 3},
    resumo_financeiro([0, 0, 0]),
)
resultado(
    "zeros entre lancamentos",
    {"receitas": 200, "despesas": 150, "saldo": 50, "maior_lancamento": 200, "quantidade": 5},
    resumo_financeiro([0, -100, 200, 0, -50]),
)
resultado(
    "duplicados que zeram o saldo",
    {"receitas": 100, "despesas": 100, "saldo": 0, "maior_lancamento": 50, "quantidade": 4},
    resumo_financeiro([50, 50, -50, -50]),
)
resultado(
    "maior no meio com sinais mistos",
    {"receitas": 1000, "despesas": 8, "saldo": 992, "maior_lancamento": 1000, "quantidade": 3},
    resumo_financeiro([-5, 1000, -3]),
)
resultado(
    "maior no inicio",
    {"receitas": 1000, "despesas": 1, "saldo": 999, "maior_lancamento": 1000, "quantidade": 2},
    resumo_financeiro([1000, -1]),
)
resultado(
    "maior no fim",
    {"receitas": 1000, "despesas": 1, "saldo": 999, "maior_lancamento": 1000, "quantidade": 2},
    resumo_financeiro([-1, 1000]),
)
resultado(
    "valores grandes",
    {
        "receitas": 1_000_000_500,
        "despesas": 1_000_000_000,
        "saldo": 500,
        "maior_lancamento": 1_000_000_000,
        "quantidade": 3,
    },
    resumo_financeiro([10**9, -(10**9), 500]),
)
resultado(
    "cem valores em padrao",
    {"receitas": 1225, "despesas": 1275, "saldo": -50, "maior_lancamento": 49, "quantidade": 100},
    resumo_financeiro([i - 50 for i in range(100)]),
)

dados_pequenos = [(i * 37) % 2001 - 1000 for i in range(2_000)]
dados_grandes = [(i * 37) % 2001 - 1000 for i in range(20_000)]
escala("n=2000", 2_000, lambda: resumo_financeiro(dados_pequenos))
escala("n=20000", 20_000, lambda: resumo_financeiro(dados_grandes))

finalizar()
