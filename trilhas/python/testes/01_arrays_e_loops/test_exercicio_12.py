"""Testes do Exercício 12 — Find Pivot Index (LeetCode 724)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_12.py")
pivot_index = sol.pivot_index

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_12.py",
    limite_ccn=5,
    metodos=["pivot_index"],
    modo="fundamentos",
)

resultado("lista vazia", -1, pivot_index([]))
resultado("um elemento", 0, pivot_index([5]))
resultado("um elemento zero", 0, pivot_index([0]))
resultado("exemplo 1 do LeetCode", 3, pivot_index([1, 7, 3, 6, 5, 6]))
resultado("exemplo 2 do LeetCode", -1, pivot_index([1, 2, 3]))
resultado("exemplo 3 do LeetCode", 0, pivot_index([2, 1, -1]))
resultado("dois elementos sem pivo", -1, pivot_index([1, -1]))
resultado("todos zeros", 0, pivot_index([0, 0, 0]))
resultado("todos iguais", 1, pivot_index([4, 4, 4]))
resultado("apenas negativos", 2, pivot_index([-1, -1, -1, -1, -1]))
resultado("pivo no fim", 2, pivot_index([1, -1, 5]))
resultado("pivo no inicio", 0, pivot_index([5, 1, -1]))
resultado("multiplos pivos devolve o menor", 0, pivot_index([0, 1, -1, 0]))
resultado("valores grandes", 1, pivot_index([10**9, 10**9, 10**9]))

original = [1, 7, 3, 6, 5, 6]
saida = pivot_index(original)
resultado("retorno com entrada preservada", 3, saida)
resultado("entrada preservada apos chamada", [1, 7, 3, 6, 5, 6], original)
resultado(
    "cem valores em padrao repetido",
    50,
    pivot_index([i % 5 for i in range(100)]),
)

dados_pequenos = [(i * 3) % 11 for i in range(2_000)]
dados_grandes = [(i * 3) % 11 for i in range(20_000)]
escala("n=2000", 2_000, lambda: pivot_index(dados_pequenos))
escala("n=20000", 20_000, lambda: pivot_index(dados_grandes))

finalizar()
