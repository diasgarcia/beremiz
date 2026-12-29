"""Testes da Prática 02 — Menor Rota entre Microserviços (BFS com Reconstrução)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/11_grafos/pratica_02.py")
menor_rota_servicos = sol.menor_rota_servicos

iniciar(
    arquivo_fonte="vida_real/11_grafos/pratica_02.py",
    limite_ccn=10,
    metodos=["menor_rota_servicos", "_reconstruir_caminho"],
    modo="vida_real",
)

resultado("origem igual destino rede vazia", ["auth"], menor_rota_servicos([], "auth", "auth"))
resultado("rede vazia destino inalcancavel", [], menor_rota_servicos([], "auth", "billing"))
resultado(
    "conexao direta",
    ["gateway", "auth"],
    menor_rota_servicos([("gateway", "auth")], "gateway", "auth"),
)
resultado(
    "rota bidirecional sentido inverso",
    ["auth", "gateway"],
    menor_rota_servicos([("gateway", "auth")], "auth", "gateway"),
)
resultado(
    "atalho mais curto que caminho longo",
    ["gateway", "users"],
    menor_rota_servicos(
        [("gateway", "auth"), ("auth", "users"), ("gateway", "users")],
        "gateway",
        "users",
    ),
)
resultado(
    "cadeia de quatro servicos",
    ["web", "gateway", "orders", "db"],
    menor_rota_servicos(
        [("web", "gateway"), ("gateway", "orders"), ("orders", "db")],
        "web",
        "db",
    ),
)
resultado(
    "componentes desconexos retorna vazio",
    [],
    menor_rota_servicos(
        [("web", "gateway"), ("analytics", "warehouse")],
        "web",
        "warehouse",
    ),
)
resultado(
    "ciclo e auto conexao nao travam busca",
    ["a", "c", "d"],
    menor_rota_servicos(
        [("a", "a"), ("a", "b"), ("b", "a"), ("b", "c"), ("c", "a"), ("c", "d")],
        "a",
        "d",
    ),
)
resultado(
    "ciclo real escolhe atalho direto",
    ["a", "c"],
    menor_rota_servicos(
        [("a", "a"), ("a", "b"), ("b", "c"), ("c", "a")],
        "a",
        "c",
    ),
)
resultado(
    "origem desconhecida na rede",
    [],
    menor_rota_servicos([("a", "b"), ("b", "c")], "fantasma", "c"),
)

rota_diamante = menor_rota_servicos(
    [("s", "x"), ("s", "y"), ("x", "t"), ("y", "t")],
    "s",
    "t",
)
resultado("diamante comprimento minimo 3 nos", 3, len(rota_diamante))
resultado("diamante comeca em s e termina em t", ("s", "t"), (rota_diamante[0], rota_diamante[-1]))

conexoes_peq = [(f"s{i}", f"s{i + 1}") for i in range(999)]
conexoes_grd = [(f"s{i}", f"s{i + 1}") for i in range(9_999)]
escala("n=1000", 1_000, lambda: menor_rota_servicos(conexoes_peq, "s0", "s999"))
escala("n=10000", 10_000, lambda: menor_rota_servicos(conexoes_grd, "s0", "s9999"))

finalizar()
