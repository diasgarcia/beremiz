"""Testes do Exercício 07 — A Estrada com Reparos Limitados."""

from beremiz_sdk import carregar_solucao, escala, finalizar, iniciar, resultado

sol = carregar_solucao("exercicios/05_janela_deslizante/exercicio_07.py")
maior_sequencia_uns_com_reparos = sol.maior_sequencia_uns_com_reparos

iniciar(
    arquivo_fonte="exercicios/05_janela_deslizante/exercicio_07.py",
    limite_ccn=8,
    metodos=["maior_sequencia_uns_com_reparos"],
    modo="fundamentos",
)

resultado("entrada vazia", 0, maior_sequencia_uns_com_reparos([], 2))
resultado("todos zeros sem reparos", 0, maior_sequencia_uns_com_reparos([0, 0, 0, 0], 0))
resultado("todos uns sem reparos", 5, maior_sequencia_uns_com_reparos([1, 1, 1, 1, 1], 0))
resultado("k maior que tamanho", 4, maior_sequencia_uns_com_reparos([0, 1, 0, 0], 10))
resultado("k igual a 1", 3, maior_sequencia_uns_com_reparos([1, 0, 1, 0, 1], 1))
resultado("k igual a n", 5, maior_sequencia_uns_com_reparos([0, 0, 0, 0, 0], 5))
resultado("exemplo classico k igual a 2", 7, maior_sequencia_uns_com_reparos([1, 1, 0, 0, 1, 1, 1, 0, 1], 2))
resultado("resposta encostada no final", 5, maior_sequencia_uns_com_reparos([0, 0, 0, 1, 0, 1, 1, 1], 1))
resultado("resposta no inicio", 4, maior_sequencia_uns_com_reparos([1, 1, 0, 1, 0, 0, 0], 1))
resultado("um elemento zero com k 1", 1, maior_sequencia_uns_com_reparos([0], 1))
resultado("um elemento zero com k 0", 0, maior_sequencia_uns_com_reparos([0], 0))

original = [1, 1, 0, 0, 1, 1, 1, 0, 1]
resultado("entrada preservada retorno", 7, maior_sequencia_uns_com_reparos(original, 2))
resultado("entrada inalterada", [1, 1, 0, 0, 1, 1, 1, 0, 1], original)

dados_pequenos = [0 if i % 4 == 0 else 1 for i in range(2_000)]
dados_grandes = [0 if i % 4 == 0 else 1 for i in range(20_000)]
escala("n=2000", 2_000, lambda: maior_sequencia_uns_com_reparos(dados_pequenos, 5))
escala("n=20000", 20_000, lambda: maior_sequencia_uns_com_reparos(dados_grandes, 5))

finalizar()
