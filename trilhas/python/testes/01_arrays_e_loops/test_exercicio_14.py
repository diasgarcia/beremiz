"""Testes do Exercício 14 — O Mapa da Caravana."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_14.py")
somas_linhas_e_colunas = sol.somas_linhas_e_colunas

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_14.py",
    limite_ccn=7,
    metodos=["somas_linhas_e_colunas"],
    modo="fundamentos",
)

resultado("matriz vazia", ([], []), somas_linhas_e_colunas([]))
resultado("um por um", ([5], [5]), somas_linhas_e_colunas([[5]]))
resultado(
    "uma linha e tres colunas",
    ([6], [1, 2, 3]),
    somas_linhas_e_colunas([[1, 2, 3]]),
)
resultado(
    "tres linhas e uma coluna",
    ([1, 2, 3], [6]),
    somas_linhas_e_colunas([[1], [2], [3]]),
)
resultado(
    "dois por dois",
    ([3, 7], [4, 6]),
    somas_linhas_e_colunas([[1, 2], [3, 4]]),
)
resultado(
    "exemplo 1 do LeetCode 1672",
    ([6, 6], [4, 4, 4]),
    somas_linhas_e_colunas([[1, 2, 3], [3, 2, 1]]),
)
resultado(
    "exemplo 2 do LeetCode 1672",
    ([6, 10, 8], [11, 13]),
    somas_linhas_e_colunas([[1, 5], [7, 3], [3, 5]]),
)
resultado(
    "negativos",
    ([-3, -1], [2, -6]),
    somas_linhas_e_colunas([[-1, -2], [3, -4]]),
)
resultado(
    "todos zeros",
    ([0, 0], [0, 0]),
    somas_linhas_e_colunas([[0, 0], [0, 0]]),
)
resultado(
    "todos iguais",
    ([10, 10, 10], [15, 15]),
    somas_linhas_e_colunas([[5, 5], [5, 5], [5, 5]]),
)
resultado(
    "valores grandes",
    ([0, 10**9], [10**9, 0]),
    somas_linhas_e_colunas([[10**9, -(10**9)], [0, 10**9]]),
)
resultado(
    "retangular tres por quatro",
    ([10, 26, 42], [15, 18, 21, 24]),
    somas_linhas_e_colunas([[1, 2, 3, 4], [5, 6, 7, 8], [9, 10, 11, 12]]),
)

original = [[1, 2], [3, 4]]
linhas, colunas = somas_linhas_e_colunas(original)
resultado("retorno separado em tupla", ([3, 7], [4, 6]), (linhas, colunas))
resultado("matriz preservada apos chamada", [[1, 2], [3, 4]], original)

matriz_dez = [[i * 10 + j for j in range(10)] for i in range(10)]
resultado(
    "dez por dez em padrao",
    ([100 * i + 45 for i in range(10)], [450 + 10 * j for j in range(10)]),
    somas_linhas_e_colunas(matriz_dez),
)

matriz_pequena = [[(i * 7 + j) % 13 for j in range(50)] for i in range(40)]
matriz_grande = [[(i * 7 + j) % 13 for j in range(200)] for i in range(100)]
escala("n=2000", 2_000, lambda: somas_linhas_e_colunas(matriz_pequena))
escala("n=20000", 20_000, lambda: somas_linhas_e_colunas(matriz_grande))

finalizar()
