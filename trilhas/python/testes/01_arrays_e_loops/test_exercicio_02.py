"""Testes do Exercício 02 — O Painel de Sobrecarga da Caravana."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_02.py")
contar_sobrecargas = sol.contar_sobrecargas

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_02.py",
    limite_ccn=4,
    metodos=["contar_sobrecargas"],
    modo="fundamentos",
)

resultado("listas vazias", 0, contar_sobrecargas([], []))
resultado("um sensor acima do limite", 1, contar_sobrecargas([5], [4]))
resultado("um sensor igual ao limite nao conta", 0, contar_sobrecargas([5], [5]))
resultado("um sensor abaixo do limite", 0, contar_sobrecargas([3], [5]))
resultado("todos acima", 3, contar_sobrecargas([10, 20, 30], [5, 15, 25]))
resultado("nenhum acima", 0, contar_sobrecargas([1, 2, 3], [10, 20, 30]))
resultado(
    "sobrecargas no inicio, meio e fim",
    3,
    contar_sobrecargas([11, 2, 13, 4, 15], [10, 2, 12, 5, 14]),
)
resultado("apenas negativos", 1, contar_sobrecargas([-5, -10, -3], [-6, -10, -1]))
resultado(
    "zeros contra limites variados",
    1,
    contar_sobrecargas([0, 0, 0], [-1, 0, 1]),
)
resultado("todos zeros", 0, contar_sobrecargas([0, 0, 0], [0, 0, 0]))
resultado("todos iguais", 0, contar_sobrecargas([7, 7, 7, 7], [7, 7, 7, 7]))
resultado(
    "duplicados com limites variados",
    2,
    contar_sobrecargas([5, 5, 5, 5], [4, 5, 6, 4]),
)
resultado(
    "valores grandes",
    1,
    contar_sobrecargas([10**9, 10**9], [10**9 - 1, 10**9]),
)
resultado(
    "vinte leituras abaixo do limite",
    0,
    contar_sobrecargas([1] * 20, [10] * 20),
)
resultado(
    "cem sensores em padrao repetido",
    40,
    contar_sobrecargas([i % 10 for i in range(100)], [5] * 100),
)

leituras_pequenas = [(i * 3) % 11 - 5 for i in range(2_000)]
limites_pequenos = [i % 5 - 2 for i in range(2_000)]
leituras_grandes = [(i * 3) % 11 - 5 for i in range(20_000)]
limites_grandes = [i % 5 - 2 for i in range(20_000)]
escala(
    "n=2000",
    2_000,
    lambda: contar_sobrecargas(leituras_pequenas, limites_pequenos),
)
escala(
    "n=20000",
    20_000,
    lambda: contar_sobrecargas(leituras_grandes, limites_grandes),
)

finalizar()
