"""Testes do Exercício 08 — A Ladeira Mais Longa."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_08.py")
maior_sequencia_subidas = sol.maior_sequencia_subidas

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_08.py",
    limite_ccn=5,
    metodos=["maior_sequencia_subidas"],
    modo="fundamentos",
)

resultado("lista vazia", 0, maior_sequencia_subidas([]))
resultado("um elemento", 0, maior_sequencia_subidas([5]))
resultado("dois elementos subindo", 1, maior_sequencia_subidas([1, 2]))
resultado("dois elementos descendo", 0, maior_sequencia_subidas([2, 1]))
resultado("dois elementos iguais", 0, maior_sequencia_subidas([2, 2]))
resultado("todos subindo", 3, maior_sequencia_subidas([1, 2, 3, 4]))
resultado("todos descendo", 0, maior_sequencia_subidas([4, 3, 2, 1]))
resultado("todos iguais", 0, maior_sequencia_subidas([4, 4, 4, 4]))
resultado("alternado", 1, maior_sequencia_subidas([1, 2, 1, 2, 1, 2]))
resultado(
    "sobe, quebra e sobe mais longo",
    3,
    maior_sequencia_subidas([1, 3, 2, 4, 5, 6, 5]),
)
resultado("empate quebra a sequencia", 1, maior_sequencia_subidas([1, 1, 2, 2, 3]))
resultado(
    "apenas negativos",
    3,
    maior_sequencia_subidas([-5, -3, -1, -4, -2, 0, 2]),
)
resultado(
    "sequencia longa no inicio",
    4,
    maior_sequencia_subidas([1, 2, 3, 4, 5, 0, 1, 2]),
)
resultado(
    "sequencia sobe no fim",
    3,
    maior_sequencia_subidas([5, 4, 3, 1, 2, 3, 4]),
)
resultado("duplicados quebrando", 2, maior_sequencia_subidas([1, 2, 3, 3, 4, 5]))
resultado("valores grandes", 1, maior_sequencia_subidas([10**9 - 1, 10**9]))
resultado(
    "cem valores em padrao repetido",
    6,
    maior_sequencia_subidas([i % 7 for i in range(100)]),
)

dados_pequenos = [(i * 3) % 11 for i in range(2_000)]
dados_grandes = [(i * 3) % 11 for i in range(20_000)]
escala("n=2000", 2_000, lambda: maior_sequencia_subidas(dados_pequenos))
escala("n=20000", 20_000, lambda: maior_sequencia_subidas(dados_grandes))

finalizar()
