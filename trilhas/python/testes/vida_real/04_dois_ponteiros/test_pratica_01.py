"""Testes da Prática 01 — Merge Estável de Logs por Timestamp."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/04_dois_ponteiros/pratica_01.py")
mesclar_logs_por_timestamp = sol.mesclar_logs_por_timestamp

iniciar(
    arquivo_fonte="vida_real/04_dois_ponteiros/pratica_01.py",
    limite_ccn=4,
    metodos=["mesclar_logs_por_timestamp"],
    modo="vida_real",
)

resultado("ambos vazios", [], mesclar_logs_por_timestamp([], []))
resultado("primeiro vazio", [(10, "b1"), (20, "b2")], mesclar_logs_por_timestamp([], [(10, "b1"), (20, "b2")]))
resultado("segundo vazio", [(5, "a1")], mesclar_logs_por_timestamp([(5, "a1")], []))
resultado(
    "intercalacao com empate estavel",
    [(100, "auth:ok"), (100, "api:req"), (110, "cache:hit"), (120, "db:query")],
    mesclar_logs_por_timestamp(
        [(100, "auth:ok"), (120, "db:query")],
        [(100, "api:req"), (110, "cache:hit")],
    ),
)
resultado(
    "estabilidade com varios empates mesma chave",
    [(50, "a1"), (50, "a2"), (50, "b1"), (50, "b2")],
    mesclar_logs_por_timestamp([(50, "a1"), (50, "a2")], [(50, "b1"), (50, "b2")]),
)
resultado(
    "mensagens nao desempata fora de estabilidade",
    [(10, "zzz"), (10, "aaa")],
    mesclar_logs_por_timestamp([(10, "zzz")], [(10, "aaa")]),
)
resultado(
    "timestamps negativos e zero",
    [(-10, "b0"), (-5, "a0"), (0, "a1"), (0, "b1")],
    mesclar_logs_por_timestamp([(-5, "a0"), (0, "a1")], [(-10, "b0"), (0, "b1")]),
)
resultado(
    "fluxo a inteiro antes de b",
    [(1, "a1"), (2, "a2"), (10, "b1"), (20, "b2")],
    mesclar_logs_por_timestamp([(1, "a1"), (2, "a2")], [(10, "b1"), (20, "b2")]),
)
resultado(
    "fluxo b inteiro antes de a",
    [(1, "b1"), (2, "b2"), (10, "a1")],
    mesclar_logs_por_timestamp([(10, "a1")], [(1, "b1"), (2, "b2")]),
)

orig_a = [(10, "a1"), (30, "a2")]
orig_b = [(20, "b1")]
resultado("preserva entradas retorno", [(10, "a1"), (20, "b1"), (30, "a2")], mesclar_logs_por_timestamp(orig_a, orig_b))
resultado("logs_a inalterado", [(10, "a1"), (30, "a2")], orig_a)
resultado("logs_b inalterado", [(20, "b1")], orig_b)

a_peq = [(i * 2, f"a{i}") for i in range(1_000)]
b_peq = [(i * 2 + 1, f"b{i}") for i in range(1_000)]
a_grd = [(i * 2, f"a{i}") for i in range(10_000)]
b_grd = [(i * 2 + 1, f"b{i}") for i in range(10_000)]
escala("n=2000", 2_000, lambda: mesclar_logs_por_timestamp(a_peq, b_peq))
escala("n=20000", 20_000, lambda: mesclar_logs_por_timestamp(a_grd, b_grd))

finalizar()
