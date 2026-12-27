"""Testes do Exercício 07 — As Subidas da Estrada."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_07.py")
contar_subidas = sol.contar_subidas

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_07.py",
    limite_ccn=4,
    metodos=["contar_subidas"],
    modo="fundamentos",
)

resultado("lista vazia", 0, contar_subidas([]))
resultado("um elemento", 0, contar_subidas([5]))
resultado("dois elementos subindo", 1, contar_subidas([1, 2]))
resultado("dois elementos descendo", 0, contar_subidas([2, 1]))
resultado("dois elementos iguais", 0, contar_subidas([2, 2]))
resultado("todos subindo", 2, contar_subidas([1, 2, 3]))
resultado("todos descendo", 0, contar_subidas([3, 2, 1]))
resultado("todos iguais", 0, contar_subidas([4, 4, 4, 4]))
resultado("sobe, desce, sobe", 2, contar_subidas([1, 3, 2, 4]))
resultado("alternado", 2, contar_subidas([1, 2, 1, 2, 1]))
resultado("apenas negativos", 2, contar_subidas([-5, -3, -6, -1]))
resultado("zeros e positivos", 2, contar_subidas([0, 0, 1, 1, 2]))
resultado("sobe e depois desce", 2, contar_subidas([1, 2, 3, 2, 1]))
resultado("valores grandes", 1, contar_subidas([10**9 - 1, 10**9]))
resultado(
    "cem valores em padrao repetido",
    80,
    contar_subidas([i % 5 for i in range(100)]),
)

dados_pequenos = [(i * 3) % 11 for i in range(2_000)]
dados_grandes = [(i * 3) % 11 for i in range(20_000)]
escala("n=2000", 2_000, lambda: contar_subidas(dados_pequenos))
escala("n=20000", 20_000, lambda: contar_subidas(dados_grandes))

finalizar()
