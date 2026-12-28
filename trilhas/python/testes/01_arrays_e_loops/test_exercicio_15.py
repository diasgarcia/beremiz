"""Testes do Exercício 15 — Richest Customer Wealth (LeetCode 1672)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_15.py")
maximum_wealth = sol.maximum_wealth

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_15.py",
    limite_ccn=6,
    metodos=["maximum_wealth"],
    modo="fundamentos",
)

resultado("matriz vazia", 0, maximum_wealth([]))
resultado("um cliente um banco", 5, maximum_wealth([[5]]))
resultado("um cliente varios bancos", 10, maximum_wealth([[1, 2, 3, 4]]))
resultado("varios clientes um banco", 3, maximum_wealth([[1], [2], [3]]))
resultado("exemplo 1 do LeetCode", 6, maximum_wealth([[1, 2, 3], [3, 2, 1]]))
resultado("exemplo 2 do LeetCode", 10, maximum_wealth([[1, 5], [7, 3], [3, 5]]))
resultado(
    "exemplo 3 do LeetCode",
    17,
    maximum_wealth([[2, 8, 7], [7, 1, 3], [1, 9, 5]]),
)
resultado("todos zeros", 0, maximum_wealth([[0, 0], [0, 0]]))
resultado("todos iguais", 10, maximum_wealth([[5, 5], [5, 5]]))
resultado("maior riqueza no inicio", 11, maximum_wealth([[10, 1], [2, 1]]))
resultado("maior riqueza no meio", 12, maximum_wealth([[1, 2], [8, 4], [1, 1]]))
resultado("maior riqueza no fim", 12, maximum_wealth([[1, 1], [2, 2], [7, 5]]))
resultado("empate no topo", 6, maximum_wealth([[1, 2, 3], [2, 2, 2]]))
resultado(
    "valores grandes",
    2_000_000_000,
    maximum_wealth([[10**9, 10**9], [10**9, 0]]),
)
resultado(
    "um cliente rico entre outros",
    100,
    maximum_wealth([[100], [1, 2, 3]]),
)

original = [[1, 2, 3], [3, 2, 1]]
saida = maximum_wealth(original)
resultado("retorno inteiro", 6, saida)
resultado("matriz preservada apos chamada", [[1, 2, 3], [3, 2, 1]], original)

matriz_dez = [[i * 10 + j for j in range(10)] for i in range(10)]
resultado("dez por dez em padrao", 945, maximum_wealth(matriz_dez))

matriz_pequena = [[(i * 7 + j) % 13 for j in range(50)] for i in range(40)]
matriz_grande = [[(i * 7 + j) % 13 for j in range(200)] for i in range(100)]
escala("n=2000", 2_000, lambda: maximum_wealth(matriz_pequena))
escala("n=20000", 20_000, lambda: maximum_wealth(matriz_grande))

finalizar()
