"""Testes do Exercício 06 — O Espelho da Caravana."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_06.py")
inverter = sol.inverter

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_06.py",
    limite_ccn=3,
    metodos=["inverter"],
    modo="fundamentos",
)

resultado("lista vazia", [], inverter([]))
resultado("um elemento", [7], inverter([7]))
resultado("tres elementos", [3, 2, 1], inverter([1, 2, 3]))
resultado("duplicados", [5, 4, 4], inverter([4, 4, 5]))
resultado("negativos e zero", [-5, 0, -2], inverter([-2, 0, -5]))
resultado("palindromo", [1, 2, 1], inverter([1, 2, 1]))
resultado("todos iguais", [4, 4, 4], inverter([4, 4, 4]))
resultado("valores grandes", [-(10**9), 0, 10**9], inverter([10**9, 0, -(10**9)]))

original = [1, 2, 3, 4, 5]
saida = inverter(original)
resultado("cinco elementos", [5, 4, 3, 2, 1], saida)
resultado("entrada preservada apos chamada", [1, 2, 3, 4, 5], original)
resultado("devolve nova lista", False, saida is original)

resultado(
    "cem valores em padrao repetido",
    [(99 - i) % 10 for i in range(100)],
    inverter([i % 10 for i in range(100)]),
)

dados_pequenos = [i % 13 for i in range(2_000)]
dados_grandes = [i % 13 for i in range(20_000)]
escala("n=2000", 2_000, lambda: inverter(dados_pequenos))
escala("n=20000", 20_000, lambda: inverter(dados_grandes))

finalizar()
