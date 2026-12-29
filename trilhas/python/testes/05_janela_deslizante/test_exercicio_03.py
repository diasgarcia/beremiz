"""Testes do Exercício 03 — Best Time to Buy and Sell Stock (LeetCode 121)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/05_janela_deslizante/exercicio_03.py")
max_profit = sol.max_profit

iniciar(
    arquivo_fonte="exercicios/05_janela_deslizante/exercicio_03.py",
    limite_ccn=6,
    metodos=["max_profit"],
    modo="fundamentos",
)

resultado("entrada vazia", 0, max_profit([]))
resultado("um dia", 0, max_profit([7]))
resultado("dois dias com lucro", 4, max_profit([1, 5]))
resultado("dois dias sem lucro", 0, max_profit([5, 1]))
resultado("exemplo 1 do LeetCode", 5, max_profit([7, 1, 5, 3, 6, 4]))
resultado("exemplo 2 do LeetCode queda continua", 0, max_profit([7, 6, 4, 3, 1]))
resultado("todos precos iguais", 0, max_profit([4, 4, 4, 4]))
resultado("melhor venda encostada no final", 9, max_profit([5, 2, 4, 1, 10]))
resultado("minimo no final nao gera lucro", 3, max_profit([2, 5, 1]))
resultado("subida continua", 4, max_profit([1, 2, 3, 4, 5]))
resultado("valores grandes com zero", 1_000_000_000, max_profit([50, 0, 10**9]))

original = [7, 1, 5, 3, 6, 4]
resultado("entrada preservada retorno", 5, max_profit(original))
resultado("entrada inalterada", [7, 1, 5, 3, 6, 4], original)

dados_pequenos = [(i * 31) % 1_000 for i in range(2_000)]
dados_grandes = [(i * 31) % 1_000 for i in range(20_000)]
escala("n=2000", 2_000, lambda: max_profit(dados_pequenos))
escala("n=20000", 20_000, lambda: max_profit(dados_grandes))

finalizar()
