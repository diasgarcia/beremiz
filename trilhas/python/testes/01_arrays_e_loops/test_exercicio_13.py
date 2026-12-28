"""Testes do Exercício 13 — Os Pares Equilibrados da Caravana."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_13.py")
contar_pares_soma = sol.contar_pares_soma

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_13.py",
    limite_ccn=5,
    metodos=["contar_pares_soma"],
    modo="fundamentos",
)

resultado("lista vazia", 0, contar_pares_soma([], 5))
resultado("um elemento", 0, contar_pares_soma([3], 5))
resultado("dois elementos somando o alvo", 1, contar_pares_soma([1, 2], 3))
resultado("dois elementos sem somar o alvo", 0, contar_pares_soma([1, 2], 4))
resultado("tres elementos", 1, contar_pares_soma([1, 2, 3], 4))
resultado("exemplo classico", 1, contar_pares_soma([2, 7, 11, 15], 9))
resultado("duplicados contam por indice", 3, contar_pares_soma([1, 1, 1], 2))
resultado("todos iguais", 6, contar_pares_soma([5, 5, 5, 5], 10))
resultado("todos zeros", 3, contar_pares_soma([0, 0, 0], 0))
resultado("negativos", 1, contar_pares_soma([-3, 4, 3, 90], 0))
resultado("apenas negativos", 1, contar_pares_soma([-5, -2, -1, -8], -10))
resultado("alvo ausente", 0, contar_pares_soma([1, 2, 3, 4], 100))
resultado("dois pares", 2, contar_pares_soma([1, 2, 3, 4], 5))
resultado("valores grandes", 1, contar_pares_soma([10**9, -(10**9), 0], 0))

original = [3, 1, 4, 1, 5]
saida = contar_pares_soma(original, 6)
resultado("cinco elementos", 2, saida)
resultado("entrada preservada apos chamada", [3, 1, 4, 1, 5], original)
resultado(
    "cem valores em padrao repetido",
    602,
    contar_pares_soma([i % 7 for i in range(100)], 7),
)

dados_pequenos = [i % 13 for i in range(200)]
dados_grandes = [i % 13 for i in range(800)]
escala("n=200", 200, lambda: contar_pares_soma(dados_pequenos, 12))
escala("n=800", 800, lambda: contar_pares_soma(dados_grandes, 12))

finalizar()
