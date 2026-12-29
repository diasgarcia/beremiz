"""Testes do Exercício 04 — Ordenação por Intercalação (Merge Sort)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/08_recursao_e_backtracking/exercicio_04.py")
ordenar_por_intercalacao = sol.ordenar_por_intercalacao

iniciar(
    arquivo_fonte="exercicios/08_recursao_e_backtracking/exercicio_04.py",
    limite_ccn=6,
    metodos=["ordenar_por_intercalacao", "_intercalar"],
    modo="fundamentos",
)

resultado("lista vazia", [], ordenar_por_intercalacao([]))
resultado("unico elemento", [7], ordenar_por_intercalacao([7]))
resultado("dois elementos ordenados", [1, 2], ordenar_por_intercalacao([1, 2]))
resultado("dois elementos invertidos", [1, 2], ordenar_por_intercalacao([2, 1]))
resultado("tres elementos", [1, 2, 3], ordenar_por_intercalacao([3, 1, 2]))
resultado("todos duplicados", [4, 4, 4, 4], ordenar_por_intercalacao([4, 4, 4, 4]))

entrada = [5, 2, 5, -1, 0, -1, 8]
saida = ordenar_por_intercalacao(entrada)
resultado("duplicados e negativos", [-1, -1, 0, 2, 5, 5, 8], saida)
resultado("entrada preservada", [5, 2, 5, -1, 0, -1, 8], entrada)

resultado("ja ordenada", [1, 2, 3, 4, 5], ordenar_por_intercalacao([1, 2, 3, 4, 5]))
resultado("ordem reversa", [1, 2, 3, 4, 5], ordenar_por_intercalacao([5, 4, 3, 2, 1]))
resultado("comprimento impar", [-10, -3, 0, 4, 9], ordenar_por_intercalacao([9, -3, 4, -10, 0]))

pequeno = [(i * 73) % 500 - 250 for i in range(400)]
grande = [(i * 73) % 5000 - 2500 for i in range(4_000)]
escala("n=400", 400, lambda: ordenar_por_intercalacao(pequeno))
escala("n=4000", 4_000, lambda: ordenar_por_intercalacao(grande))

finalizar()
