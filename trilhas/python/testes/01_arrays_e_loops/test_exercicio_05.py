"""Testes do Exercício 05 — As Pegadas do Fardo."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/01_arrays_e_loops/exercicio_05.py")
primeira_e_ultima_posicao = sol.primeira_e_ultima_posicao

iniciar(
    arquivo_fonte="exercicios/01_arrays_e_loops/exercicio_05.py",
    limite_ccn=5,
    metodos=["primeira_e_ultima_posicao"],
    modo="fundamentos",
)

resultado("lista vazia", (-1, -1), primeira_e_ultima_posicao([], 5))
resultado("um elemento igual", (0, 0), primeira_e_ultima_posicao([5], 5))
resultado("um elemento diferente", (-1, -1), primeira_e_ultima_posicao([5], 6))
resultado("ocorrencia unica no meio", (1, 1), primeira_e_ultima_posicao([1, 2, 3], 2))
resultado("duplicado adjacente", (1, 2), primeira_e_ultima_posicao([3, 8, 8, 1], 8))
resultado(
    "tres ocorrencias",
    (0, 4),
    primeira_e_ultima_posicao([4, 2, 4, 1, 4], 4),
)
resultado("alvo ausente", (-1, -1), primeira_e_ultima_posicao([1, 2, 3], 9))
resultado("alvo no inicio e no fim", (0, 3), primeira_e_ultima_posicao([7, 2, 3, 7], 7))
resultado(
    "apenas negativos",
    (0, 2),
    primeira_e_ultima_posicao([-5, -10, -5], -5),
)
resultado(
    "negativos ausente",
    (-1, -1),
    primeira_e_ultima_posicao([-5, -10, -3], -1),
)
resultado("zero repetido", (1, 3), primeira_e_ultima_posicao([1, 0, 2, 0], 0))
resultado("todos iguais", (0, 3), primeira_e_ultima_posicao([7, 7, 7, 7], 7))
resultado(
    "valores grandes",
    (0, 1),
    primeira_e_ultima_posicao([10**9, 10**9, 0], 10**9),
)
resultado(
    "cem valores em padrao repetido",
    (9, 99),
    primeira_e_ultima_posicao([i % 10 for i in range(100)], 9),
)

dados_pequenos = [i % 7 for i in range(2_000)]
dados_grandes = [i % 7 for i in range(20_000)]
escala("n=2000", 2_000, lambda: primeira_e_ultima_posicao(dados_pequenos, 3))
escala("n=20000", 20_000, lambda: primeira_e_ultima_posicao(dados_grandes, 3))

finalizar()
