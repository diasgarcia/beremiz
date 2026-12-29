"""Testes da Prática 03 — Fechamento do Carrinho de Compras."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/01_arrays_e_loops/pratica_03.py")
fechar_carrinho = sol.fechar_carrinho

iniciar(
    arquivo_fonte="vida_real/01_arrays_e_loops/pratica_03.py",
    limite_ccn=6,
    metodos=["fechar_carrinho"],
    modo="vida_real",
)

resultado(
    "carrinho vazio",
    {"subtotal": 0, "desconto": 0, "total": 0, "quantidade_total": 0, "linhas": 0, "produto_mais_caro": ""},
    fechar_carrinho([]),
)
resultado(
    "uma linha abaixo do limite",
    {"subtotal": 750, "desconto": 0, "total": 750, "quantidade_total": 3, "linhas": 1, "produto_mais_caro": "caneta"},
    fechar_carrinho([("caneta", 3, 250)]),
)
resultado(
    "uma linha no limite exato",
    {"subtotal": 100_000, "desconto": 10_000, "total": 90_000, "quantidade_total": 1, "linhas": 1, "produto_mais_caro": "notebook"},
    fechar_carrinho([("notebook", 1, 100_000)]),
)
resultado(
    "uma linha abaixo do limite por um centavo",
    {"subtotal": 99_999, "desconto": 0, "total": 99_999, "quantidade_total": 1, "linhas": 1, "produto_mais_caro": "tablet"},
    fechar_carrinho([("tablet", 1, 99_999)]),
)

original = [("monitor", 2, 80_000), ("mouse", 5, 4_000)]
saida = fechar_carrinho(original)
resultado(
    "exemplo misto acima do limite",
    {"subtotal": 180_000, "desconto": 18_000, "total": 162_000, "quantidade_total": 7, "linhas": 2, "produto_mais_caro": "monitor"},
    saida,
)
resultado("itens preservados", [("monitor", 2, 80_000), ("mouse", 5, 4_000)], original)
resultado(
    "exemplo misto abaixo do limite",
    {"subtotal": 47_500, "desconto": 0, "total": 47_500, "quantidade_total": 6, "linhas": 3, "produto_mais_caro": "teclado"},
    fechar_carrinho([("teclado", 1, 30_000), ("mouse", 2, 5_000), ("cabo", 3, 2_500)]),
)
resultado(
    "muitas unidades de produto barato",
    {"subtotal": 125_000, "desconto": 12_500, "total": 112_500, "quantidade_total": 500, "linhas": 1, "produto_mais_caro": "clipe"},
    fechar_carrinho([("clipe", 500, 250)]),
)
resultado(
    "desconto com divisao inteira truncada",
    {"subtotal": 100_001, "desconto": 10_000, "total": 90_001, "quantidade_total": 1, "linhas": 1, "produto_mais_caro": "parafuso"},
    fechar_carrinho([("parafuso", 1, 100_001)]),
)
resultado(
    "empate no preco fica com o primeiro",
    {"subtotal": 15_000, "desconto": 0, "total": 15_000, "quantidade_total": 3, "linhas": 2, "produto_mais_caro": "alpha"},
    fechar_carrinho([("alpha", 1, 5_000), ("beta", 2, 5_000)]),
)
resultado(
    "mais caro no fim",
    {"subtotal": 75_100, "desconto": 0, "total": 75_100, "quantidade_total": 3, "linhas": 3, "produto_mais_caro": "b"},
    fechar_carrinho([("a", 1, 100), ("b", 1, 50_000), ("c", 1, 25_000)]),
)
resultado(
    "mais caro no inicio",
    {"subtotal": 145_000, "desconto": 14_500, "total": 130_500, "quantidade_total": 3, "linhas": 3, "produto_mais_caro": "top"},
    fechar_carrinho([("top", 1, 90_000), ("medio", 1, 45_000), ("barato", 1, 10_000)]),
)
resultado(
    "produto gratis junto com pago",
    {"subtotal": 1_500, "desconto": 0, "total": 1_500, "quantidade_total": 4, "linhas": 2, "produto_mais_caro": "adesivo"},
    fechar_carrinho([("brinde", 1, 0), ("adesivo", 3, 500)]),
)
resultado(
    "todos os precos zero",
    {"subtotal": 0, "desconto": 0, "total": 0, "quantidade_total": 3, "linhas": 2, "produto_mais_caro": "amostra"},
    fechar_carrinho([("amostra", 2, 0), ("brinde", 1, 0)]),
)
resultado(
    "nomes repetidos em linhas separadas",
    {"subtotal": 5_000, "desconto": 0, "total": 5_000, "quantidade_total": 5, "linhas": 2, "produto_mais_caro": "agua"},
    fechar_carrinho([("agua", 2, 1_000), ("agua", 3, 1_000)]),
)
resultado(
    "valores grandes",
    {"subtotal": 100_000_000, "desconto": 10_000_000, "total": 90_000_000, "quantidade_total": 100, "linhas": 1, "produto_mais_caro": "servidor"},
    fechar_carrinho([("servidor", 100, 1_000_000)]),
)
resultado(
    "cem linhas no limite exato",
    {"subtotal": 100_000, "desconto": 10_000, "total": 90_000, "quantidade_total": 100, "linhas": 100, "produto_mais_caro": "p"},
    fechar_carrinho([("p", 1, 1_000)] * 100),
)

dados_pequenos = [("p", 1, (i * 37) % 1000) for i in range(2_000)]
dados_grandes = [("p", 1, (i * 37) % 1000) for i in range(20_000)]
escala("n=2000", 2_000, lambda: fechar_carrinho(dados_pequenos))
escala("n=20000", 20_000, lambda: fechar_carrinho(dados_grandes))

finalizar()
