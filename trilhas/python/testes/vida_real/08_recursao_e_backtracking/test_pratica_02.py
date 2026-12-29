"""Testes da Prática 02 — Catálogo de SKUs de Variantes de Produto."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/08_recursao_e_backtracking/pratica_02.py")
gerar_skus_variantes = sol.gerar_skus_variantes

iniciar(
    arquivo_fonte="vida_real/08_recursao_e_backtracking/pratica_02.py",
    limite_ccn=7,
    metodos=["gerar_skus_variantes"],
    modo="vida_real",
)

resultado("prefixo e atributos vazios", [], gerar_skus_variantes("", []))
resultado("apenas prefixo sem atributos", ["ITEM"], gerar_skus_variantes(" item ", []))
resultado("grupo vazio zera combinacoes", [], gerar_skus_variantes("cam", [["azul"], []]))
resultado("unico grupo unitario", ["CAN-VERMELHO"], gerar_skus_variantes("can", [["vermelho"]]))
resultado(
    "duas dimensoes cor x tamanho",
    ["CAM-AZUL-P", "CAM-AZUL-M", "CAM-PRETO-P", "CAM-PRETO-M"],
    gerar_skus_variantes("cam", [["azul", "preto"], ["p", "m"]]),
)
resultado(
    "tres dimensoes cor x tamanho x voltagem",
    [
        "CAF-INOX-P-110V",
        "CAF-INOX-P-220V",
        "CAF-PRETA-P-110V",
        "CAF-PRETA-P-220V",
    ],
    gerar_skus_variantes("caf", [[" inox ", "preta"], ["p"], ["110v", "220v"]]),
)
resultado(
    "sem prefixo usa apenas atributos",
    ["AZUL-P", "AZUL-M"],
    gerar_skus_variantes("   ", [["azul"], ["p", "m"]]),
)

originais = [["a", "b"], ["1", "2"]]
saida = gerar_skus_variantes("sku", originais)
resultado("normalizacao caixa", ["SKU-A-1", "SKU-A-2", "SKU-B-1", "SKU-B-2"], saida)
resultado("entrada preservada", [["a", "b"], ["1", "2"]], originais)

pequeno = [[f"c{i}" for i in range(10)], [f"t{i}" for i in range(10)]]
grande = [[f"c{i}" for i in range(40)], [f"t{i}" for i in range(25)]]
escala("n=100", 100, lambda: gerar_skus_variantes("p", pequeno))
escala("n=1000", 1_000, lambda: gerar_skus_variantes("p", grande))

finalizar()
