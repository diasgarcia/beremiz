"""Testes do Exercício 10 — 3Sum (LeetCode 15)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/04_dois_ponteiros/exercicio_10.py")
three_sum = sol.three_sum

iniciar(
    arquivo_fonte="exercicios/04_dois_ponteiros/exercicio_10.py",
    limite_ccn=8,
    metodos=["three_sum", "_coletar_pares_complementares"],
    modo="fundamentos",
)

resultado("array vazio", [], three_sum([]))
resultado("um elemento", [], three_sum([0]))
resultado("dois elementos", [], three_sum([-1, 1]))
resultado("exemplo 1 do LeetCode", [[-1, -1, 2], [-1, 0, 1]], three_sum([-1, 0, 1, 2, -1, -4]))
resultado("exemplo 2 do LeetCode sem solucao", [], three_sum([0, 1, 1]))
resultado("exemplo 3 do LeetCode todos zeros", [[0, 0, 0]], three_sum([0, 0, 0]))
resultado("muitos zeros retorna apenas uma tripla", [[0, 0, 0]], three_sum([0, 0, 0, 0, 0]))
resultado("todos negativos", [], three_sum([-5, -3, -2, -1]))
resultado("todos positivos", [], three_sum([1, 2, 3, 5]))
resultado("duplicados consecutivos no inicio e fim", [[-2, 0, 2]], three_sum([-2, -2, 0, 0, 2, 2]))
resultado("multiplas triplas com duplicados", [[-4, 1, 3], [-4, 2, 2], [-2, -1, 3], [-2, 0, 2], [-1, 0, 1]], three_sum([-4, -2, -1, 0, 1, 2, 3, -2, 2]))

original = [-1, 0, 1, 2, -1, -4]
resultado("entrada preservada retorno", [[-1, -1, 2], [-1, 0, 1]], three_sum(original))
resultado("entrada inalterada", [-1, 0, 1, 2, -1, -4], original)

dados_pequenos = [(i * 17) % 41 - 20 for i in range(100)]
dados_grandes = [(i * 17) % 81 - 40 for i in range(300)]
escala("n=100", 100, lambda: three_sum(dados_pequenos))
escala("n=300", 300, lambda: three_sum(dados_grandes))

finalizar()
