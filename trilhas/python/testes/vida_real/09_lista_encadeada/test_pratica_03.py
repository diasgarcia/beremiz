"""Testes da Prática 03 — Buffer de Alta Frequência nas Pontas com deque."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/09_lista_encadeada/pratica_03.py")
aplicar_edicoes_inicio_e_fim = sol.aplicar_edicoes_inicio_e_fim

iniciar(
    arquivo_fonte="vida_real/09_lista_encadeada/pratica_03.py",
    limite_ccn=9,
    metodos=["aplicar_edicoes_inicio_e_fim", "_aplicar_evento"],
    modo="vida_real",
)

resultado("tudo vazio", [], aplicar_edicoes_inicio_e_fim([], []))
resultado("sem eventos preserva ordem", [1, 2, 3], aplicar_edicoes_inicio_e_fim([1, 2, 3], []))
resultado(
    "remocoes em buffer vazio sao seguras",
    [9],
    aplicar_edicoes_inicio_e_fim([], [("remover_inicio", 0), ("remover_fim", 0), ("inicio", 9)]),
)
resultado(
    "insercoes inicio e fim",
    [1, 2, 3, 4],
    aplicar_edicoes_inicio_e_fim([2, 3], [("inicio", 1), ("fim", 4)]),
)
resultado(
    "rotacao positiva e remocao fim",
    [3, 1],
    aplicar_edicoes_inicio_e_fim([1, 2, 3], [("rotacionar", 1), ("remover_fim", 0)]),
)
resultado(
    "rotacao negativa e remocao inicio",
    [3, 1],
    aplicar_edicoes_inicio_e_fim([1, 2, 3], [("rotacionar", -1), ("remover_inicio", 0)]),
)
resultado(
    "pilha de insercoes no inicio inverte ordem",
    [30, 20, 10],
    aplicar_edicoes_inicio_e_fim([], [("inicio", 10), ("inicio", 20), ("inicio", 30)]),
)
resultado(
    "esvazia e repovoa",
    [100],
    aplicar_edicoes_inicio_e_fim([1, 2], [("remover_inicio", 0), ("remover_fim", 0), ("fim", 100)]),
)

originais = [5, 6]
saida = aplicar_edicoes_inicio_e_fim(originais, [("inicio", 4), ("fim", 7)])
resultado("resultado com preservacao", [4, 5, 6, 7], saida)
resultado("entrada original intacta", [5, 6], originais)

ev_p = [("inicio", i) for i in range(2_000)]
ev_g = [("inicio", i) for i in range(20_000)]
escala("n=2000", 2_000, lambda: aplicar_edicoes_inicio_e_fim([], ev_p))
escala("n=20000", 20_000, lambda: aplicar_edicoes_inicio_e_fim([], ev_g))

finalizar()
