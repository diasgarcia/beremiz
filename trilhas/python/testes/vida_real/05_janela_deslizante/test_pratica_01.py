"""Testes da Prática 01 — Média Móvel de Séries Temporais."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/05_janela_deslizante/pratica_01.py")
media_movel = sol.media_movel

iniciar(
    arquivo_fonte="vida_real/05_janela_deslizante/pratica_01.py",
    limite_ccn=6,
    metodos=["media_movel"],
    modo="vida_real",
)

resultado("entrada vazia", [], media_movel([], 7))
resultado("janela zero", [], media_movel([10.0, 20.0], 0))
resultado("janela negativa", [], media_movel([10.0, 20.0], -3))
resultado("janela maior que tamanho", [], media_movel([10.0, 20.0], 3))
resultado("janela igual a 1", [10.0, 12.0, 14.0], media_movel([10.0, 12.0, 14.0], 1))
resultado("janela igual a n", [2.0], media_movel([1.0, 2.0, 3.0], 3))
resultado("media movel tamanho 2", [15.0, 25.0, 35.0], media_movel([10.0, 20.0, 30.0, 40.0], 2))
resultado("arredondamento a 4 casas", [1.3333, 2.3333], media_movel([1.0, 1.0, 2.0, 4.0], 3))
resultado("serie constante", [5.5, 5.5, 5.5], media_movel([5.5, 5.5, 5.5, 5.5, 5.5], 3))
resultado("valores negativos", [-3.0, -4.0], media_movel([-2.0, -4.0, -4.0], 2))
resultado(
    "media movel de 7 dias",
    [4.0, 5.0, 6.0],
    media_movel([1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0], 7),
)

original = [10.0, 20.0, 30.0, 40.0]
resultado("entrada preservada retorno", [15.0, 25.0, 35.0], media_movel(original, 2))
resultado("entrada inalterada", [10.0, 20.0, 30.0, 40.0], original)

dados_pequenos = [float(i % 100) for i in range(2_000)]
dados_grandes = [float(i % 100) for i in range(20_000)]
escala("n=2000", 2_000, lambda: media_movel(dados_pequenos, 7))
escala("n=20000", 20_000, lambda: media_movel(dados_grandes, 7))

finalizar()
