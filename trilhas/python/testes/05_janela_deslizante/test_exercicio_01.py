"""Testes do Exercício 01 — A Moldura de Soma Máxima."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/05_janela_deslizante/exercicio_01.py")
maior_soma_janela_fixa = sol.maior_soma_janela_fixa

iniciar(
    arquivo_fonte="exercicios/05_janela_deslizante/exercicio_01.py",
    limite_ccn=8,
    metodos=["maior_soma_janela_fixa"],
    modo="fundamentos",
)

resultado("entrada vazia", None, maior_soma_janela_fixa([], 3))
resultado("k igual a zero", None, maior_soma_janela_fixa([1, 2, 3], 0))
resultado("k negativo", None, maior_soma_janela_fixa([1, 2, 3], -2))
resultado("k maior que tamanho", None, maior_soma_janela_fixa([1, 2], 3))
resultado("k igual a 1", 9, maior_soma_janela_fixa([3, 9, 2, 5], 1))
resultado("k igual a n", 10, maior_soma_janela_fixa([3, 5, 2], 3))
resultado("todos iguais", 12, maior_soma_janela_fixa([4, 4, 4, 4, 4], 3))
resultado("todos negativos", -7, maior_soma_janela_fixa([-5, -2, -8, -1], 2))
resultado("resposta no inicio", 15, maior_soma_janela_fixa([8, 7, 1, 2, 3], 2))
resultado("resposta no meio", 16, maior_soma_janela_fixa([4, 2, 1, 7, 8, 1], 3))
resultado("resposta encostada no final", 19, maior_soma_janela_fixa([1, 2, 3, 9, 10], 2))
resultado("valores grandes", 2_000_000_000, maior_soma_janela_fixa([0, 10**9, 10**9], 2))

original = [4, 2, 1, 7, 8, 1]
resultado("entrada preservada retorno", 16, maior_soma_janela_fixa(original, 3))
resultado("entrada inalterada", [4, 2, 1, 7, 8, 1], original)

dados_pequenos = [(i * 19) % 100 - 40 for i in range(2_000)]
dados_grandes = [(i * 19) % 100 - 40 for i in range(20_000)]
escala("n=2000", 2_000, lambda: maior_soma_janela_fixa(dados_pequenos, 500))
escala("n=20000", 20_000, lambda: maior_soma_janela_fixa(dados_grandes, 5_000))

finalizar()
