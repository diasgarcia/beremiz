"""Testes do Exercício 04 — O Fardo Procurado."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_04.py")
contem = sol.contem

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_04.py",
    limite_ccn=4,
    metodos=["contem"],
    modo="fundamentos",
)

resultado("lista vazia", False, contem([], 5))
resultado("um elemento encontrado", True, contem([5], 5))
resultado("um elemento ausente", False, contem([5], 6))
resultado("alvo no inicio", True, contem([3, 8, 1, 4], 3))
resultado("alvo no meio", True, contem([3, 8, 1, 4], 8))
resultado("alvo no fim", True, contem([3, 8, 1, 4], 4))
resultado("alvo ausente", False, contem([3, 8, 1, 4], 9))
resultado("apenas negativos encontrado", True, contem([-5, -10, -3], -10))
resultado("apenas negativos ausente", False, contem([-5, -10, -3], -1))
resultado("alvo zero presente", True, contem([1, 0, -1], 0))
resultado("alvo zero ausente", False, contem([1, 2, 3], 0))
resultado("duplicados encontrado", True, contem([7, 7, 7, 7], 7))
resultado("todos iguais alvo diferente", False, contem([7, 7, 7, 7], 8))
resultado("valores grandes", True, contem([10**9, -(10**9), 0], -(10**9)))
resultado(
    "cem valores em padrao repetido",
    True,
    contem([i % 10 for i in range(100)], 9),
)

dados_pequenos = [i % 7 for i in range(2_000)]
dados_grandes = [i % 7 for i in range(20_000)]
escala("n=2000", 2_000, lambda: contem(dados_pequenos, -1))
escala("n=20000", 20_000, lambda: contem(dados_grandes, -1))

finalizar()
