"""Testes da Prática 01 — Faturamento por Categoria e Status."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("vida_real/03_hashmap_e_hashset/pratica_01.py")
agrupar_faturamento = sol.agrupar_faturamento

iniciar(
    arquivo_fonte="vida_real/03_hashmap_e_hashset/pratica_01.py",
    limite_ccn=6,
    metodos=["agrupar_faturamento"],
    modo="vida_real",
)

resultado("lista vazia", {}, agrupar_faturamento([]))
resultado(
    "um pedido",
    {"livros": {"pago": 4500}},
    agrupar_faturamento([("livros", "pago", 4500)]),
)
resultado(
    "normalizacao de caixa e espacos",
    {"livros": {"pago": 8000, "pendente": 2000}, "jogos": {"pago": 12000}},
    agrupar_faturamento(
        [
            (" Livros ", "pago", 5000),
            ("LIVROS", " PAGO ", 3000),
            ("livros", "Pendente", 2000),
            ("Jogos", "pago", 12000),
        ]
    ),
)
resultado(
    "estornos negativos e zeros",
    {"eletronicos": {"pago": 10000, "estornado": -2500, "cancelado": 0}},
    agrupar_faturamento(
        [
            ("eletronicos", "pago", 10000),
            ("eletronicos", "estornado", -2500),
            ("eletronicos", "cancelado", 0),
        ]
    ),
)
resultado(
    "ignora categoria ou status vazios",
    {"casa": {"pago": 1500}},
    agrupar_faturamento(
        [
            ("", "pago", 999),
            ("   ", "pago", 999),
            ("casa", "   ", 999),
            ("casa", "pago", 1500),
        ]
    ),
)
resultado(
    "todos invalidos",
    {},
    agrupar_faturamento([("", "", 100), (" ", "pago", 200)]),
)
resultado(
    "retorno eh dict comum nao defaultdict",
    (dict, dict),
    (
        type(agrupar_faturamento([("a", "b", 1)])),
        type(agrupar_faturamento([("a", "b", 1)])["a"]),
    ),
)

entrada = [("livros", "pago", 100), ("livros", "pago", 200)]
resultado("soma mesma categoria e status", {"livros": {"pago": 300}}, agrupar_faturamento(entrada))
resultado("entrada preservada", [("livros", "pago", 100), ("livros", "pago", 200)], entrada)

categorias = ["livros", "jogos", "casa", "moda"]
statuses = ["pago", "pendente", "cancelado"]
pequeno = [(categorias[i % 4], statuses[i % 3], 100 + i) for i in range(2_000)]
grande = [(categorias[i % 4], statuses[i % 3], 100 + i) for i in range(20_000)]
escala("n=2000", 2_000, lambda: agrupar_faturamento(pequeno))
escala("n=20000", 20_000, lambda: agrupar_faturamento(grande))

finalizar()
