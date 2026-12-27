"""Testes do Exercício 03 — Os Fardos da Caravana."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_03.py")
maior_e_menor = sol.maior_e_menor

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_03.py",
    limite_ccn=6,
    metodos=["maior_e_menor"],
    modo="fundamentos",
)

resultado("lista vazia", None, maior_e_menor([]))
resultado("um elemento", (7, 7), maior_e_menor([7]))
resultado("positivos variados", (9, 1), maior_e_menor([3, 9, 1]))
resultado("apenas negativos", (-2, -9), maior_e_menor([-5, -2, -9]))
resultado("todos zeros", (0, 0), maior_e_menor([0, 0, 0]))
resultado("todos iguais", (4, 4), maior_e_menor([4, 4, 4]))
resultado("maior no inicio", (10, 1), maior_e_menor([10, 1, 5]))
resultado("maior no fim", (10, 1), maior_e_menor([1, 5, 10]))
resultado("menor repetido no inicio e no fim", (8, -3), maior_e_menor([-3, 4, 8, 0, -3]))
resultado("positivos e negativos", (10, -10), maior_e_menor([-10, 0, 10, 3]))
resultado("valores grandes", (10**9, -(10**9)), maior_e_menor([10**9, -(10**9), 0]))
resultado("zero e um negativo", (0, -1), maior_e_menor([0, -1, 0]))
resultado(
    "cem valores em padrao repetido",
    (9, 0),
    maior_e_menor([i % 10 for i in range(100)]),
)

dados_pequenos = [(i * 7) % 101 - 50 for i in range(2_000)]
dados_grandes = [(i * 7) % 101 - 50 for i in range(20_000)]
escala("n=2000", 2_000, lambda: maior_e_menor(dados_pequenos))
escala("n=20000", 20_000, lambda: maior_e_menor(dados_grandes))

finalizar()
