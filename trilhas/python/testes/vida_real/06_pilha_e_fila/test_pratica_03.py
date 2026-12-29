"""Testes da Prática 03 — Despachante de Jobs por Prioridade."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/06_pilha_e_fila/pratica_03.py")
processar_jobs_prioridade = sol.processar_jobs_prioridade

iniciar(
    arquivo_fonte="vida_real/06_pilha_e_fila/pratica_03.py",
    limite_ccn=6,
    metodos=["processar_jobs_prioridade"],
    modo="vida_real",
)

resultado("entrada vazia", [], processar_jobs_prioridade([]))
resultado("processar fila vazia", [], processar_jobs_prioridade([("PROCESSAR", 0, "")]))
resultado(
    "apenas enfileiramentos sem processar",
    [],
    processar_jobs_prioridade([("ENFILEIRAR", 1, "a"), ("ENFILEIRAR", 2, "b")]),
)
resultado(
    "prioridade e desempate fifo",
    ["alerta", "backup", "relatorio"],
    processar_jobs_prioridade(
        [
            ("ENFILEIRAR", 3, "relatorio"),
            ("ENFILEIRAR", 1, "alerta"),
            ("ENFILEIRAR", 1, "backup"),
            ("PROCESSAR", 0, ""),
            ("PROCESSAR", 0, ""),
            ("PROCESSAR", 0, ""),
        ]
    ),
)
resultado(
    "chegada intercalada mais urgente",
    ["email", "emergencia", "log"],
    processar_jobs_prioridade(
        [
            ("ENFILEIRAR", 5, "log"),
            ("ENFILEIRAR", 2, "email"),
            ("PROCESSAR", 0, ""),
            ("ENFILEIRAR", 0, "emergencia"),
            ("PROCESSAR", 0, ""),
            ("PROCESSAR", 0, ""),
            ("PROCESSAR", 0, ""),
        ]
    ),
)
resultado(
    "prioridades negativas e empate de nomes iguais",
    ["critico", "critico", "normal"],
    processar_jobs_prioridade(
        [
            ("ENFILEIRAR", 0, "normal"),
            ("ENFILEIRAR", -10, "critico"),
            ("ENFILEIRAR", -10, "critico"),
            ("PROCESSAR", 0, ""),
            ("PROCESSAR", 0, ""),
            ("PROCESSAR", 0, ""),
        ]
    ),
)
resultado(
    "todos com mesma prioridade preservam ordem de chegada",
    ["z", "a", "m"],
    processar_jobs_prioridade(
        [
            ("ENFILEIRAR", 1, "z"),
            ("ENFILEIRAR", 1, "a"),
            ("ENFILEIRAR", 1, "m"),
            ("PROCESSAR", 0, ""),
            ("PROCESSAR", 0, ""),
            ("PROCESSAR", 0, ""),
        ]
    ),
)

originais = [("ENFILEIRAR", 2, "x"), ("PROCESSAR", 0, "")]
resultado("entrada preservada", ["x"], processar_jobs_prioridade(originais))
resultado("lista original intacta", [("ENFILEIRAR", 2, "x"), ("PROCESSAR", 0, "")], originais)

eventos_pequenos = [("ENFILEIRAR", (i * 19) % 50, f"j{i}") for i in range(1_000)] + [
    ("PROCESSAR", 0, "") for _ in range(1_000)
]
eventos_grandes = [("ENFILEIRAR", (i * 19) % 50, f"j{i}") for i in range(10_000)] + [
    ("PROCESSAR", 0, "") for _ in range(10_000)
]
escala("n=2000", 2_000, lambda: processar_jobs_prioridade(eventos_pequenos))
escala("n=20000", 20_000, lambda: processar_jobs_prioridade(eventos_grandes))

finalizar()
