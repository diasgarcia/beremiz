"""Testes do Exercício 04 — Minimum Size Subarray Sum (LeetCode 209)."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/05_janela_deslizante/exercicio_04.py")
min_subarray_len = sol.min_subarray_len

iniciar(
    arquivo_fonte="exercicios/05_janela_deslizante/exercicio_04.py",
    limite_ccn=7,
    metodos=["min_subarray_len"],
    modo="fundamentos",
)

resultado("entrada vazia", 0, min_subarray_len(5, []))
resultado("nenhuma janela valida", 0, min_subarray_len(11, [1, 1, 1, 1, 1, 1, 1, 1]))
resultado("um elemento atinge target", 1, min_subarray_len(4, [5]))
resultado("um elemento insuficiente", 0, min_subarray_len(6, [5]))
resultado("exemplo 1 do LeetCode", 2, min_subarray_len(7, [2, 3, 1, 2, 4, 3]))
resultado("exemplo 2 do LeetCode tamanho 1", 1, min_subarray_len(4, [1, 4, 4]))
resultado("janela inteira necessaria", 5, min_subarray_len(15, [1, 2, 3, 4, 5]))
resultado("todos iguais", 3, min_subarray_len(10, [4, 4, 4, 4, 4]))
resultado("resposta encostada no final", 1, min_subarray_len(10, [1, 2, 3, 4, 12]))
resultado("resposta encostada no inicio", 1, min_subarray_len(10, [12, 1, 2, 3]))
resultado("valores grandes", 2, min_subarray_len(1_500_000_000, [10**9, 10**9, 1]))

original = [2, 3, 1, 2, 4, 3]
resultado("entrada preservada retorno", 2, min_subarray_len(7, original))
resultado("entrada inalterada", [2, 3, 1, 2, 4, 3], original)

dados_pequenos = [1 + (i % 9) for i in range(2_000)]
dados_grandes = [1 + (i % 9) for i in range(20_000)]
escala("n=2000", 2_000, lambda: min_subarray_len(100, dados_pequenos))
escala("n=20000", 20_000, lambda: min_subarray_len(100, dados_grandes))

finalizar()
