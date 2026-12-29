"""Testes da Prática 03 — Janela de Logs por Timestamp."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/07_busca_binaria/pratica_03.py")
buscar_eventos_no_intervalo = sol.buscar_eventos_no_intervalo

iniciar(
    arquivo_fonte="vida_real/07_busca_binaria/pratica_03.py",
    limite_ccn=6,
    metodos=["buscar_eventos_no_intervalo"],
    modo="vida_real",
)

amostra = [
    (100, "boot"),
    (120, "auth"),
    (120, "query"),
    (150, "timeout"),
    (200, "ok"),
]

resultado("logs vazios", [], buscar_eventos_no_intervalo([], 100, 200))
resultado("intervalo invertido", [], buscar_eventos_no_intervalo(amostra, 200, 100))
resultado("intervalo classico com duplicados", ["auth", "query", "timeout"], buscar_eventos_no_intervalo(amostra, 120, 150))
resultado("timestamp unico exato duplicado", ["auth", "query"], buscar_eventos_no_intervalo(amostra, 120, 120))
resultado("intervalo sem eventos no meio", [], buscar_eventos_no_intervalo(amostra, 121, 149))
resultado("intervalo antes de todos os logs", [], buscar_eventos_no_intervalo(amostra, 0, 50))
resultado("intervalo depois de todos os logs", [], buscar_eventos_no_intervalo(amostra, 300, 400))
resultado("intervalo cobre todos os logs", ["boot", "auth", "query", "timeout", "ok"], buscar_eventos_no_intervalo(amostra, 0, 999))
resultado("unico evento na fronteira inicial", ["boot"], buscar_eventos_no_intervalo(amostra, 100, 100))
resultado("unico evento na fronteira final", ["ok"], buscar_eventos_no_intervalo(amostra, 200, 200))

copia_original = list(amostra)
resultado("entrada preservada", ["boot", "auth", "query"], buscar_eventos_no_intervalo(amostra, 100, 120))
resultado("lista original intacta", copia_original, amostra)

logs_pequenos = [(i * 10, f"ev-{i}") for i in range(2_000)]
logs_grandes = [(i * 10, f"ev-{i}") for i in range(20_000)]
escala("n=2000", 2_000, lambda: buscar_eventos_no_intervalo(logs_pequenos, 10_000, 10_050))
escala("n=20000", 20_000, lambda: buscar_eventos_no_intervalo(logs_grandes, 100_000, 100_050))

finalizar()
