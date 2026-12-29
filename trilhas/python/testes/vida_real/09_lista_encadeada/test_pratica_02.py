"""Testes da Prática 02 — Playlist Circular com deque."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/09_lista_encadeada/pratica_02.py")
controlar_playlist_circular = sol.controlar_playlist_circular

iniciar(
    arquivo_fonte="vida_real/09_lista_encadeada/pratica_02.py",
    limite_ccn=9,
    metodos=["controlar_playlist_circular", "_executar_comando"],
    modo="vida_real",
)

resultado("playlist vazia atual", [None], controlar_playlist_circular([], ["atual"]))
resultado(
    "navegacao e remocao em playlist vazia",
    [None, None],
    controlar_playlist_circular([], ["proximo", "anterior", "remover", "atual", "remover", "atual"]),
)
resultado(
    "unica faixa gira em torno de si",
    ["Solo", "Solo", "Solo"],
    controlar_playlist_circular(["Solo"], ["atual", "proximo", "atual", "anterior", "atual"]),
)
resultado(
    "navegacao circular frente e tras",
    ["A", "B", "C", "A", "C"],
    controlar_playlist_circular(
        ["A", "B", "C"],
        ["atual", "proximo", "atual", "proximo", "atual", "proximo", "atual", "anterior", "atual"],
    ),
)
resultado(
    "remocao segura da faixa atual ate esvaziar",
    ["A", "B", None],
    controlar_playlist_circular(["A", "B"], ["atual", "remover", "atual", "remover", "atual", "remover"]),
)
resultado(
    "adicionar em playlist vazia e navegar",
    [None, "X", "Y", "X"],
    controlar_playlist_circular(
        [],
        ["atual", "adicionar:X", "atual", "adicionar:Y", "proximo", "atual", "proximo", "atual"],
    ),
)
resultado(
    "sem comandos retorna vazio",
    [],
    controlar_playlist_circular(["A", "B"], []),
)

originais = ["F1", "F2", "F3"]
saida = controlar_playlist_circular(originais, ["proximo", "remover", "atual"])
resultado("remover no meio da rotacao", ["F3"], saida)
resultado("lista original preservada", ["F1", "F2", "F3"], originais)

cmds_p = ["proximo", "anterior", "atual"] * 300
cmds_g = ["proximo", "anterior", "atual"] * 3_000
escala("q=900", 900, lambda: controlar_playlist_circular(["A", "B", "C", "D"], cmds_p))
escala("q=9000", 9_000, lambda: controlar_playlist_circular(["A", "B", "C", "D"], cmds_g))

finalizar()
