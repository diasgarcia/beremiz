"""Testes do Exercício 09 — Max Consecutive Ones (LeetCode 485)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_09.py")
max_consecutive_ones = sol.max_consecutive_ones

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_09.py",
    limite_ccn=5,
    metodos=["max_consecutive_ones"],
    modo="fundamentos",
)

resultado("lista vazia", 0, max_consecutive_ones([]))
resultado("apenas zeros", 0, max_consecutive_ones([0, 0, 0]))
resultado("um elemento um", 1, max_consecutive_ones([1]))
resultado("um elemento zero", 0, max_consecutive_ones([0]))
resultado("todos uns", 4, max_consecutive_ones([1, 1, 1, 1]))
resultado(
    "exemplo 1 do LeetCode",
    3,
    max_consecutive_ones([1, 1, 0, 1, 1, 1]),
)
resultado(
    "exemplo 2 do LeetCode",
    2,
    max_consecutive_ones([1, 0, 1, 1, 0, 1]),
)
resultado("sequencia no inicio", 3, max_consecutive_ones([1, 1, 1, 0, 1]))
resultado("sequencia no fim", 3, max_consecutive_ones([1, 0, 1, 1, 1]))
resultado("alternado", 1, max_consecutive_ones([1, 0, 1, 0, 1, 0, 1]))
resultado("duas sequencias iguais", 2, max_consecutive_ones([1, 1, 0, 1, 1]))
resultado(
    "sequencia longa no meio",
    4,
    max_consecutive_ones([0, 1, 1, 1, 1, 0, 1]),
)
resultado(
    "cem valores em padrao repetido",
    3,
    max_consecutive_ones([1 if i % 5 < 3 else 0 for i in range(100)]),
)
resultado("cem uns seguidos", 100, max_consecutive_ones([1] * 100))

dados_pequenos = [0 if i % 7 == 0 else 1 for i in range(2_000)]
dados_grandes = [0 if i % 7 == 0 else 1 for i in range(20_000)]
escala("n=2000", 2_000, lambda: max_consecutive_ones(dados_pequenos))
escala("n=20000", 20_000, lambda: max_consecutive_ones(dados_grandes))

finalizar()
