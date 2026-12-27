"""Testes do Exercício 11 — Running Sum of 1d Array (LeetCode 1480)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_11.py")
running_sum = sol.running_sum

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_11.py",
    limite_ccn=3,
    metodos=["running_sum"],
    modo="fundamentos",
)

resultado("lista vazia", [], running_sum([]))
resultado("um elemento", [7], running_sum([7]))
resultado("exemplo 1 do LeetCode", [1, 3, 6, 10], running_sum([1, 2, 3, 4]))
resultado("exemplo 2 do LeetCode", [1, 2, 3, 4, 5], running_sum([1, 1, 1, 1, 1]))
resultado(
    "exemplo 3 do LeetCode",
    [3, 4, 6, 16, 17],
    running_sum([3, 1, 2, 10, 1]),
)
resultado("negativos e zero", [-2, -2, -7], running_sum([-2, 0, -5]))
resultado("alternando sinais", [1, 0, 2, 0], running_sum([1, -1, 2, -2]))
resultado("duplicados", [4, 8, 13], running_sum([4, 4, 5]))
resultado("palindromo", [1, 3, 4], running_sum([1, 2, 1]))
resultado("todos zeros", [0, 0, 0], running_sum([0, 0, 0]))
resultado("apenas negativos", [-5, -7, -8], running_sum([-5, -2, -1]))
resultado(
    "valores grandes",
    [10**9, 0, 10**9],
    running_sum([10**9, -(10**9), 10**9]),
)

original = [3, 1, 2, 5, 4]
saida = running_sum(original)
resultado("cinco elementos", [3, 4, 6, 11, 15], saida)
resultado("entrada preservada apos chamada", [3, 1, 2, 5, 4], original)
resultado("devolve nova lista", False, saida is original)

dados_cem = [i % 5 for i in range(100)]
esperado_cem = []
acumulado = 0
for valor in dados_cem:
    acumulado += valor
    esperado_cem.append(acumulado)
resultado("cem valores em padrao repetido", esperado_cem, running_sum(dados_cem))

dados_pequenos = [(i * 3) % 11 for i in range(2_000)]
dados_grandes = [(i * 3) % 11 for i in range(20_000)]
escala("n=2000", 2_000, lambda: running_sum(dados_pequenos))
escala("n=20000", 20_000, lambda: running_sum(dados_grandes))

finalizar()
