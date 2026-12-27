"""Testes do Exercício 10 — O Peso Acumulado da Caravana."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_10.py")
somas_anteriores = sol.somas_anteriores

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_10.py",
    limite_ccn=3,
    metodos=["somas_anteriores"],
    modo="fundamentos",
)

resultado("lista vazia", [], somas_anteriores([]))
resultado("um elemento", [0], somas_anteriores([7]))
resultado("dois elementos", [0, 2], somas_anteriores([2, 5]))
resultado("tres elementos", [0, 1, 3], somas_anteriores([1, 2, 3]))
resultado("exemplo do enunciado", [0, 2, 3], somas_anteriores([2, 1, 3]))
resultado("duplicados", [0, 4, 8], somas_anteriores([4, 4, 5]))
resultado("negativos e zero", [0, -2, -2], somas_anteriores([-2, 0, -5]))
resultado("palindromo", [0, 1, 3], somas_anteriores([1, 2, 1]))
resultado("todos iguais", [0, 4, 8], somas_anteriores([4, 4, 4]))
resultado("todos zeros", [0, 0, 0], somas_anteriores([0, 0, 0]))
resultado("apenas negativos", [0, -5, -7], somas_anteriores([-5, -2, -1]))
resultado(
    "valores grandes",
    [0, 10**9, 0],
    somas_anteriores([10**9, -(10**9), 10**9]),
)

original = [3, 1, 2, 5, 4]
saida = somas_anteriores(original)
resultado("cinco elementos", [0, 3, 4, 6, 11], saida)
resultado("entrada preservada apos chamada", [3, 1, 2, 5, 4], original)
resultado("devolve nova lista", False, saida is original)

dados_cem = [i % 5 for i in range(100)]
esperado_cem = []
acumulado = 0
for valor in dados_cem:
    esperado_cem.append(acumulado)
    acumulado += valor
resultado("cem valores em padrao repetido", esperado_cem, somas_anteriores(dados_cem))

dados_pequenos = [(i * 3) % 11 for i in range(2_000)]
dados_grandes = [(i * 3) % 11 for i in range(20_000)]
escala("n=2000", 2_000, lambda: somas_anteriores(dados_pequenos))
escala("n=20000", 20_000, lambda: somas_anteriores(dados_grandes))

finalizar()
