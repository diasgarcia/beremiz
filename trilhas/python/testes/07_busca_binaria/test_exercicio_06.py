"""Testes do Exercício 06 — Busca na Tabela do Califa."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/07_busca_binaria/exercicio_06.py")
buscar_matriz_ordenada = sol.buscar_matriz_ordenada

iniciar(
    arquivo_fonte="exercicios/07_busca_binaria/exercicio_06.py",
    limite_ccn=7,
    metodos=["buscar_matriz_ordenada"],
    modo="fundamentos",
)

matriz_ex = [[1, 3, 5, 7], [10, 11, 16, 20], [23, 30, 34, 60]]

resultado("matriz vazia", False, buscar_matriz_ordenada([], 3))
resultado("matriz com linha vazia", False, buscar_matriz_ordenada([[]], 3))
resultado("um por um encontrado", True, buscar_matriz_ordenada([[5]], 5))
resultado("um por um ausente", False, buscar_matriz_ordenada([[5]], 4))
resultado("uma linha varias colunas", True, buscar_matriz_ordenada([[1, 4, 9, 12]], 9))
resultado("varias linhas uma coluna", True, buscar_matriz_ordenada([[1], [4], [9], [12]], 9))
resultado("encontrado na primeira linha", True, buscar_matriz_ordenada(matriz_ex, 3))
resultado("ausente entre linhas", False, buscar_matriz_ordenada(matriz_ex, 13))
resultado("canto superior esquerdo", True, buscar_matriz_ordenada(matriz_ex, 1))
resultado("canto inferior direito", True, buscar_matriz_ordenada(matriz_ex, 60))
resultado("alvo menor que todos", False, buscar_matriz_ordenada(matriz_ex, 0))
resultado("alvo maior que todos", False, buscar_matriz_ordenada(matriz_ex, 100))

matriz_pequena = [[i * 50 + j for j in range(50)] for i in range(40)]
matriz_grande = [[i * 200 + j for j in range(200)] for i in range(100)]
escala("n=2000", 2_000, lambda: buscar_matriz_ordenada(matriz_pequena, 1_999))
escala("n=20000", 20_000, lambda: buscar_matriz_ordenada(matriz_grande, 19_999))

finalizar()
