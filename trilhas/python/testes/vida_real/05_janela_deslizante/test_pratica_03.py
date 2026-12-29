"""Testes da Prática 03 — Detecção de Pico de Erros em Stream de Eventos."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/05_janela_deslizante/pratica_03.py")
maior_pico_erros_janela = sol.maior_pico_erros_janela

iniciar(
    arquivo_fonte="vida_real/05_janela_deslizante/pratica_03.py",
    limite_ccn=9,
    metodos=["maior_pico_erros_janela", "_codigo_predominante"],
    modo="vida_real",
)

resultado("stream vazio", (0, None), maior_pico_erros_janela([], 10))
resultado("unico evento", (1, "500"), maior_pico_erros_janela([(100, "500")], 10))
resultado(
    "pico no inicio com codigo predominante",
    (3, "503"),
    maior_pico_erros_janela([(10, "500"), (12, "503"), (15, "503"), (40, "500")], 10),
)
resultado(
    "desempate lexicografico no codigo",
    (2, "500"),
    maior_pico_erros_janela([(1, "502"), (2, "500")], 5),
)
resultado(
    "empate entre janelas mantem a primeira",
    (2, "503"),
    maior_pico_erros_janela([(1, "503"), (2, "503"), (50, "500"), (51, "500")], 5),
)
resultado(
    "borda inclusiva t_fim menos t_inicio igual a janela",
    (3, "timeout"),
    maior_pico_erros_janela([(10, "timeout"), (15, "500"), (20, "timeout")], 10),
)
resultado(
    "janela zero agrupa apenas mesmo segundo",
    (3, "502"),
    maior_pico_erros_janela([(1, "500"), (2, "502"), (2, "502"), (2, "500"), (3, "500")], 0),
)
resultado(
    "pico encostado no final do stream",
    (4, "504"),
    maior_pico_erros_janela([(1, "500"), (50, "504"), (51, "504"), (52, "500"), (55, "504")], 5),
)
resultado(
    "todos erros mesmo codigo",
    (4, "500"),
    maior_pico_erros_janela([(0, "500"), (1, "500"), (2, "500"), (3, "500")], 10),
)
resultado(
    "codigos expirados nao poluem predominante",
    (3, "503"),
    maior_pico_erros_janela([(0, "500"), (1, "500"), (20, "503"), (21, "503"), (22, "504")], 5),
)

original = [(10, "500"), (12, "503"), (15, "503")]
resultado("entrada preservada retorno", (3, "503"), maior_pico_erros_janela(original, 10))
resultado("entrada inalterada", [(10, "500"), (12, "503"), (15, "503")], original)

codigos = ["500", "502", "503", "504", "timeout"]
ev_peq = [(i // 2, codigos[i % 5]) for i in range(2_000)]
ev_grd = [(i // 2, codigos[i % 5]) for i in range(20_000)]
escala("n=2000", 2_000, lambda: maior_pico_erros_janela(ev_peq, 30))
escala("n=20000", 20_000, lambda: maior_pico_erros_janela(ev_grd, 30))

finalizar()
