"""Testes do Exercício 01 — O Balanço da Caravana."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_01.py")
soma_e_produto = sol.soma_e_produto

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_01.py",
    limite_ccn=3,
    metodos=["soma_e_produto"],
    modo="fundamentos",
)

resultado("lista vazia", (0, 1), soma_e_produto([]))
resultado("um elemento", (7, 7), soma_e_produto([7]))
resultado("positivos", (9, 24), soma_e_produto([2, 3, 4]))
resultado("apenas negativos", (-5, 6), soma_e_produto([-2, -3]))
resultado("negativos e positivos", (0, -100), soma_e_produto([-10, 10]))
resultado("todos zeros", (0, 0), soma_e_produto([0, 0, 0]))
resultado("todos iguais", (12, 64), soma_e_produto([4, 4, 4]))
resultado("neutros um e menos um", (2, -1), soma_e_produto([1, -1, 1, 1]))
resultado(
    "valores grandes",
    (2_000_000, 1_000_000_000_000),
    soma_e_produto([10**6, 10**6]),
)

dados_pequenos = [(i % 3) - 1 for i in range(2_000)]
dados_grandes = [(i % 3) - 1 for i in range(20_000)]
escala("n=2000", 2_000, lambda: soma_e_produto(dados_pequenos))
escala("n=20000", 20_000, lambda: soma_e_produto(dados_grandes))

finalizar()
