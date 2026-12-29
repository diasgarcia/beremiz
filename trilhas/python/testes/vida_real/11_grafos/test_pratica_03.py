"""Testes da Prática 03 — Análise de Impacto em Cascata (Blast Radius)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/11_grafos/pratica_03.py")
analisar_impacto_cascata = sol.analisar_impacto_cascata

iniciar(
    arquivo_fonte="vida_real/11_grafos/pratica_03.py",
    limite_ccn=8,
    metodos=[
        "analisar_impacto_cascata",
        "_construir_grafo_reverso",
        "_proxima_camada",
    ],
    modo="vida_real",
)

resultado(
    "mapa vazio",
    {
        "servico_afetado": "db",
        "total_impactados": 0,
        "profundidade_maxima": 0,
        "camadas": [],
    },
    analisar_impacto_cascata({}, "db"),
)
resultado(
    "servico folha sem dependentes",
    {
        "servico_afetado": "web",
        "total_impactados": 0,
        "profundidade_maxima": 0,
        "camadas": [],
    },
    analisar_impacto_cascata({"web": ["api"], "api": ["db"]}, "web"),
)

mapa_cadeia = {"api": ["db"], "web": ["api"], "mobile": ["api"]}
copia_controle = {k: list(v) for k, v in mapa_cadeia.items()}
resultado(
    "propagacao em duas camadas com ordenacao alfabetica",
    {
        "servico_afetado": "db",
        "total_impactados": 3,
        "profundidade_maxima": 2,
        "camadas": [["api"], ["mobile", "web"]],
    },
    analisar_impacto_cascata(mapa_cadeia, "db"),
)
resultado("entrada preservada sem mutacao", copia_controle, mapa_cadeia)

resultado(
    "diamante conta servico apenas na menor camada",
    {
        "servico_afetado": "auth",
        "total_impactados": 3,
        "profundidade_maxima": 2,
        "camadas": [["billing", "orders"], ["checkout"]],
    },
    analisar_impacto_cascata(
        {
            "orders": ["auth"],
            "billing": ["auth"],
            "checkout": ["orders", "billing"],
        },
        "auth",
    ),
)
resultado(
    "atalho coloca servico na camada 1 mesmo com caminho mais longo",
    {
        "servico_afetado": "cache",
        "total_impactados": 2,
        "profundidade_maxima": 1,
        "camadas": [["api", "worker"]],
    },
    analisar_impacto_cascata(
        {
            "api": ["cache"],
            "worker": ["api", "cache"],
        },
        "cache",
    ),
)
resultado(
    "ciclo entre microservicos nao gera loop infinito",
    {
        "servico_afetado": "svc_a",
        "total_impactados": 2,
        "profundidade_maxima": 2,
        "camadas": [["svc_b"], ["svc_c"]],
    },
    analisar_impacto_cascata(
        {
            "svc_a": ["svc_c"],
            "svc_b": ["svc_a"],
            "svc_c": ["svc_b"],
        },
        "svc_a",
    ),
)
resultado(
    "auto dependencia ignorada na contagem",
    {
        "servico_afetado": "core",
        "total_impactados": 1,
        "profundidade_maxima": 1,
        "camadas": [["edge"]],
    },
    analisar_impacto_cascata({"core": ["core"], "edge": ["core"]}, "core"),
)
resultado(
    "componentes desconexos nao sao atingidos",
    {
        "servico_afetado": "db_a",
        "total_impactados": 1,
        "profundidade_maxima": 1,
        "camadas": [["svc_a"]],
    },
    analisar_impacto_cascata(
        {"svc_a": ["db_a"], "svc_b": ["db_b"], "web_b": ["svc_b"]},
        "db_a",
    ),
)
resultado(
    "servico inexistente no mapa",
    {
        "servico_afetado": "inexistente",
        "total_impactados": 0,
        "profundidade_maxima": 0,
        "camadas": [],
    },
    analisar_impacto_cascata({"api": ["db"]}, "inexistente"),
)

deps_peq = {f"s{i}": [f"s{i - 1}"] for i in range(1, 500)}
deps_grd = {f"s{i}": [f"s{i - 1}"] for i in range(1, 5_000)}
escala("n=500", 500, lambda: analisar_impacto_cascata(deps_peq, "s0"))
escala("n=5000", 5_000, lambda: analisar_impacto_cascata(deps_grd, "s0"))

finalizar()
