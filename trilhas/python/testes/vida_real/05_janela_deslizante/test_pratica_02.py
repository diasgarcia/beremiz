"""Testes da Prática 02 — Rate Limiter de Janela Deslizante por Usuário."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/05_janela_deslizante/pratica_02.py")
avaliar_requisicoes_rate_limit = sol.avaliar_requisicoes_rate_limit

iniciar(
    arquivo_fonte="vida_real/05_janela_deslizante/pratica_02.py",
    limite_ccn=8,
    metodos=["avaliar_requisicoes_rate_limit"],
    modo="vida_real",
)

resultado("entrada vazia", [], avaliar_requisicoes_rate_limit([], 10, 2))
resultado("limite zero bloqueia tudo", [False, False], avaliar_requisicoes_rate_limit([("a", 1), ("b", 2)], 10, 0))
resultado(
    "borda exata ts minus janela expira",
    [True, True, False, True],
    avaliar_requisicoes_rate_limit([("ana", 1), ("ana", 2), ("ana", 5), ("ana", 11)], 10, 2),
)
resultado(
    "requisicao bloqueada nao consome cota",
    [True, False, False, True],
    avaliar_requisicoes_rate_limit([("ana", 0), ("ana", 5), ("ana", 9), ("ana", 10)], 10, 1),
)
resultado(
    "isolamento entre usuarios",
    [True, True, False, False, True],
    avaliar_requisicoes_rate_limit([("ana", 1), ("bob", 1), ("ana", 2), ("bob", 2), ("bia", 2)], 10, 1),
)
resultado(
    "multiplas requisicoes no mesmo timestamp",
    [True, True, False],
    avaliar_requisicoes_rate_limit([("ana", 5), ("ana", 5), ("ana", 5)], 10, 2),
)
resultado(
    "janela de 1 segundo",
    [True, False, True, True],
    avaliar_requisicoes_rate_limit([("ana", 1), ("ana", 1), ("ana", 2), ("ana", 3)], 1, 1),
)
resultado(
    "limite alto permite todas",
    [True, True, True, True],
    avaliar_requisicoes_rate_limit([("ana", 1), ("ana", 2), ("ana", 3), ("ana", 4)], 10, 10),
)
resultado(
    "rajada seguida de pausa longa",
    [True, True, False, True, True],
    avaliar_requisicoes_rate_limit([("u1", 10), ("u1", 12), ("u1", 15), ("u1", 100), ("u1", 101)], 20, 2),
)

original = [("ana", 1), ("ana", 2), ("ana", 5)]
resultado("entrada preservada retorno", [True, True, False], avaliar_requisicoes_rate_limit(original, 10, 2))
resultado("entrada inalterada", [("ana", 1), ("ana", 2), ("ana", 5)], original)

ev_peq = [(f"u{i % 20}", i) for i in range(2_000)]
ev_grd = [(f"u{i % 20}", i) for i in range(20_000)]
escala("n=2000", 2_000, lambda: avaliar_requisicoes_rate_limit(ev_peq, 100, 3))
escala("n=20000", 20_000, lambda: avaliar_requisicoes_rate_limit(ev_grd, 100, 3))

finalizar()
