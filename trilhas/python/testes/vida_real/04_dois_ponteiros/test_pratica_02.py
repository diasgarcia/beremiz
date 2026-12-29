"""Testes da Prática 02 — Compactação e Deduplicação de ETL Ordenado."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/04_dois_ponteiros/pratica_02.py")
compactar_registros_etl = sol.compactar_registros_etl

iniciar(
    arquivo_fonte="vida_real/04_dois_ponteiros/pratica_02.py",
    limite_ccn=5,
    metodos=["compactar_registros_etl"],
    modo="vida_real",
)

resultado("lista vazia", [], compactar_registros_etl([]))
resultado("unico registro", [("cpu", 10)], compactar_registros_etl([("cpu", 10)]))
resultado("chaves todas unicas", [("a", 1), ("b", 2), ("c", 3)], compactar_registros_etl([("a", 1), ("b", 2), ("c", 3)]))
resultado("todos mesma chave", [("disk", 60)], compactar_registros_etl([("disk", 10), ("disk", 20), ("disk", 30)]))
resultado(
    "multiplos grupos com duplicados",
    [("cpu", 25), ("mem", 60), ("net", 5)],
    compactar_registros_etl([("cpu", 10), ("cpu", 15), ("mem", 40), ("mem", 20), ("net", 5)]),
)
resultado(
    "valores negativos que cancelam",
    [("a", 0), ("b", -15)],
    compactar_registros_etl([("a", 5), ("a", -5), ("b", -10), ("b", -5)]),
)
resultado(
    "valores zero preservam chave",
    [("k1", 0), ("k2", 0)],
    compactar_registros_etl([("k1", 0), ("k1", 0), ("k2", 0)]),
)
resultado(
    "duplicados apenas no inicio e fim",
    [("alpha", 11), ("beta", 7), ("gamma", 100)],
    compactar_registros_etl([("alpha", 5), ("alpha", 6), ("beta", 7), ("gamma", 40), ("gamma", 60)]),
)
resultado(
    "valores grandes",
    [("big", 2_000_000_000)],
    compactar_registros_etl([("big", 10**9), ("big", 10**9)]),
)

original = [("cpu", 10), ("cpu", 15), ("mem", 40)]
resultado("entrada preservada retorno", [("cpu", 25), ("mem", 40)], compactar_registros_etl(original))
resultado("entrada inalterada", [("cpu", 10), ("cpu", 15), ("mem", 40)], original)

dados_pequenos = [(f"k{i // 4:05d}", i % 10) for i in range(2_000)]
dados_grandes = [(f"k{i // 4:05d}", i % 10) for i in range(20_000)]
escala("n=2000", 2_000, lambda: compactar_registros_etl(dados_pequenos))
escala("n=20000", 20_000, lambda: compactar_registros_etl(dados_grandes))

finalizar()
