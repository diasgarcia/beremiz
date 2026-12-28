"""Testes da Prática 02 — Métricas de SLA de um Lote de Requisições."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/01_arrays_e_loops/pratica_02.py")
metricas_sla = sol.metricas_sla

iniciar(
    arquivo_fonte="vida_real/01_arrays_e_loops/pratica_02.py",
    limite_ccn=7,
    metodos=["metricas_sla"],
    modo="vida_real",
)

resultado(
    "lote vazio",
    {"total": 0, "media_ms": 0.0, "maxima_ms": 0, "acima_do_limite": 0, "percentual_acima": 0.0},
    metricas_sla([], 100),
)
resultado(
    "um abaixo do limite",
    {"total": 1, "media_ms": 50.0, "maxima_ms": 50, "acima_do_limite": 0, "percentual_acima": 0.0},
    metricas_sla([50], 100),
)
resultado(
    "um igual ao limite",
    {"total": 1, "media_ms": 100.0, "maxima_ms": 100, "acima_do_limite": 0, "percentual_acima": 0.0},
    metricas_sla([100], 100),
)
resultado(
    "um acima do limite",
    {"total": 1, "media_ms": 101.0, "maxima_ms": 101, "acima_do_limite": 1, "percentual_acima": 100.0},
    metricas_sla([101], 100),
)

original = [100, 200, 300, 400]
saida = metricas_sla(original, 250)
resultado(
    "exemplo misto",
    {"total": 4, "media_ms": 250.0, "maxima_ms": 400, "acima_do_limite": 2, "percentual_acima": 50.0},
    saida,
)
resultado("latencias preservadas", [100, 200, 300, 400], original)
resultado(
    "cinco requisicoes",
    {"total": 5, "media_ms": 300.0, "maxima_ms": 500, "acima_do_limite": 2, "percentual_acima": 40.0},
    metricas_sla([100, 200, 300, 400, 500], 300),
)
resultado(
    "todos zeros",
    {"total": 4, "media_ms": 0.0, "maxima_ms": 0, "acima_do_limite": 0, "percentual_acima": 0.0},
    metricas_sla([0, 0, 0, 0], 0),
)
resultado(
    "todos iguais ao limite",
    {"total": 4, "media_ms": 200.0, "maxima_ms": 200, "acima_do_limite": 0, "percentual_acima": 0.0},
    metricas_sla([200, 200, 200, 200], 200),
)
resultado(
    "todos acima do limite",
    {"total": 4, "media_ms": 165.0, "maxima_ms": 180, "acima_do_limite": 4, "percentual_acima": 100.0},
    metricas_sla([150, 160, 170, 180], 100),
)
resultado(
    "cinco com fronteira no limite",
    {"total": 5, "media_ms": 124.0, "maxima_ms": 200, "acima_do_limite": 3, "percentual_acima": 60.0},
    metricas_sla([90, 150, 110, 70, 200], 100),
)
resultado(
    "limite zero",
    {"total": 4, "media_ms": 1.5, "maxima_ms": 3, "acima_do_limite": 3, "percentual_acima": 75.0},
    metricas_sla([0, 1, 2, 3], 0),
)
resultado(
    "valores grandes",
    {
        "total": 4,
        "media_ms": 500_000_000.25,
        "maxima_ms": 1_000_000_001,
        "acima_do_limite": 1,
        "percentual_acima": 25.0,
    },
    metricas_sla([10**9, 10**9 + 1, 0, 0], 10**9),
)
resultado(
    "dez logs de exemplo",
    {
        "total": 10,
        "media_ms": 148.5,
        "maxima_ms": 310,
        "acima_do_limite": 5,
        "percentual_acima": 50.0,
    },
    metricas_sla([85, 220, 95, 100, 310, 45, 180, 70, 250, 130], 100),
)
resultado(
    "cem requisicoes em padrao",
    {
        "total": 100,
        "media_ms": 100.0,
        "maxima_ms": 200,
        "acima_do_limite": 40,
        "percentual_acima": 40.0,
    },
    metricas_sla([(i % 5) * 50 for i in range(100)], 100),
)
resultado(
    "fronteira do limite",
    {"total": 4, "media_ms": 100.0, "maxima_ms": 101, "acima_do_limite": 1, "percentual_acima": 25.0},
    metricas_sla([99, 100, 101, 100], 100),
)
resultado(
    "todos abaixo do limite",
    {"total": 4, "media_ms": 25.0, "maxima_ms": 40, "acima_do_limite": 0, "percentual_acima": 0.0},
    metricas_sla([10, 20, 30, 40], 100),
)

dados_pequenos = [(i * 37) % 500 for i in range(2_000)]
dados_grandes = [(i * 37) % 500 for i in range(20_000)]
escala("n=2000", 2_000, lambda: metricas_sla(dados_pequenos, 250))
escala("n=20000", 20_000, lambda: metricas_sla(dados_grandes, 250))

finalizar()
