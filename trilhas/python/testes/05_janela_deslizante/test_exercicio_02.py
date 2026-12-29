"""Testes do Exercício 02 — A Caravana Dentro do Orçamento."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/05_janela_deslizante/exercicio_02.py")
maior_subarray_ate_orcamento = sol.maior_subarray_ate_orcamento

iniciar(
    arquivo_fonte="exercicios/05_janela_deslizante/exercicio_02.py",
    limite_ccn=8,
    metodos=["maior_subarray_ate_orcamento"],
    modo="fundamentos",
)

resultado("entrada vazia", 0, maior_subarray_ate_orcamento([], 10))
resultado("orcamento negativo", 0, maior_subarray_ate_orcamento([1, 2, 3], -1))
resultado("nenhuma janela valida", 0, maior_subarray_ate_orcamento([5, 6, 7], 4))
resultado("um elemento cabe", 1, maior_subarray_ate_orcamento([5], 5))
resultado("um elemento excede", 0, maior_subarray_ate_orcamento([6], 5))
resultado("todos zeros com orcamento zero", 4, maior_subarray_ate_orcamento([0, 0, 0, 0], 0))
resultado("janela inteira cabe", 4, maior_subarray_ate_orcamento([2, 2, 2, 2], 10))
resultado("exemplo classico", 4, maior_subarray_ate_orcamento([3, 1, 2, 7, 4, 2, 1, 1, 5], 8))
resultado("resposta encostada no final", 4, maior_subarray_ate_orcamento([9, 9, 1, 1, 1, 1], 4))
resultado("elemento isolado gigante no meio", 3, maior_subarray_ate_orcamento([2, 2, 100, 1, 1, 1], 4))
resultado("todos iguais tamanho exato", 3, maior_subarray_ate_orcamento([3, 3, 3, 3, 3], 9))

original = [3, 1, 2, 7, 4, 2, 1, 1, 5]
resultado("entrada preservada retorno", 4, maior_subarray_ate_orcamento(original, 8))
resultado("entrada inalterada", [3, 1, 2, 7, 4, 2, 1, 1, 5], original)

dados_pequenos = [1 + (i % 7) for i in range(2_000)]
dados_grandes = [1 + (i % 7) for i in range(20_000)]
escala("n=2000", 2_000, lambda: maior_subarray_ate_orcamento(dados_pequenos, 50))
escala("n=20000", 20_000, lambda: maior_subarray_ate_orcamento(dados_grandes, 50))

finalizar()
